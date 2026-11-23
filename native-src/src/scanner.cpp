#if !defined(__ANDROID__) && !defined(_FILE_OFFSET_BITS)
#define _FILE_OFFSET_BITS 64
#endif
#include "qpic_jni.hpp"

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <exception>
#include <limits>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

namespace {

constexpr jint kIncludeDirs = 0x01, kIncludeHidden = 0x02, kCheckNoMedia = 0x08;
constexpr jint kMetadata = 0xf0;  // any one of these bits requests both fields
constexpr char kCallbackSignature[] = "(CIJLjava/lang/String;)V";
using Extensions = std::unordered_map<std::uint32_t, char>;

struct Scanner {
    Scanner(jmethodID method, jweak owner) : method(method), owner(owner) {}
    const jmethodID method;
    std::atomic<bool> cancelled{false};
    std::mutex mutex;
    jweak owner;  // declaring class; released by fsDestroyScanner
    Extensions extensions;
};
qpic::Handles<Scanner> scanners;

std::uint32_t extensionKey(std::string_view suffix) {
    std::uint32_t key = 0;
    for (size_t i = 0; i < std::min<size_t>(4, suffix.size()); ++i) {
        // Plain char was signed on x86 (MOVSX) and unsigned on ARM (LDRB).
        // Convert to unsigned *after* promotion, before the left shift.
        const auto folded = static_cast<std::uint32_t>(suffix[i]) | 0x20u;
        key |= folded << (8 * i);
    }
    return key;
}

void parseExtensions(Extensions& out, std::string_view config) {
    for (size_t slash = config.find('/'); slash != std::string_view::npos;) {
        const size_t next = config.find('/', slash + 1);
        const auto token = config.substr(slash + 1, next - (slash + 1));
        if (token.size() >= 2 && (token[0] == 'I' || token[0] == 'V')) {
            // The first entry for a packed key wins, including collisions.
            out.emplace(extensionKey(token.substr(1)), token[0]);
        }
        slash = next;
    }
}

char classify(Scanner& scanner, std::string_view name) {
    const size_t dot = name.rfind('.');
    if (dot == std::string_view::npos) return 0;
    const auto suffix = name.substr(dot + 1);
    if (suffix.empty() || suffix.size() > 4) return 0;
    const auto key = extensionKey(suffix);
    std::lock_guard<std::mutex> lock(scanner.mutex);
    const auto it = scanner.extensions.find(key);
    return it == scanner.extensions.end() ? 0 : it->second;
}

// Verify the supplied Method is the instance overload we can invoke. Holding
// just its ID and a weak class reference doesn't keep a class loader alive.
jmethodID callbackMethod(JNIEnv* env, jobject reflected, jclass& owner) {
    if (!reflected) return nullptr;
    jclass methodClass = env->FindClass("java/lang/reflect/Method");
    if (!methodClass || !env->IsInstanceOf(reflected, methodClass)) return nullptr;
    const auto getOwner = env->GetMethodID(methodClass, "getDeclaringClass", "()Ljava/lang/Class;");
    if (!getOwner) return nullptr;
    const auto getName = env->GetMethodID(methodClass, "getName", "()Ljava/lang/String;");
    if (!getName) return nullptr;
    owner = static_cast<jclass>(env->CallObjectMethod(reflected, getOwner));
    if (env->ExceptionCheck() || !owner) return nullptr;
    auto name = static_cast<jstring>(env->CallObjectMethod(reflected, getName));
    if (env->ExceptionCheck() || !name) return nullptr;
    qpic::UtfChars text(env, name);
    if (!text.get()) return nullptr;
    const auto id = env->FromReflectedMethod(reflected);
    if (!id) return nullptr;
    const auto expected = env->GetMethodID(owner, text.get(), kCallbackSignature);
    if (!expected) {
        if (env->ExceptionCheck()) env->ExceptionClear();  // no such instance overload
        return nullptr;
    }
    return expected == id ? id : nullptr;
}

bool acceptsReceiver(JNIEnv* env, Scanner& scanner, jobject folder) {
    std::lock_guard<std::mutex> lock(scanner.mutex);
    if (!scanner.owner) return false;
    auto owner = static_cast<jclass>(env->NewLocalRef(scanner.owner));
    if (!owner) return false;
    const bool ok = env->IsInstanceOf(folder, owner);
    env->DeleteLocalRef(owner);
    return ok;  // a matching receiver itself keeps the method's class live
}

// JNI's NewStringUTF takes modified UTF-8, while POSIX d_name can also be
// ordinary four-byte UTF-8 or arbitrary bytes. Preserve modified UTF-8 code
// units, decode supplementary characters, and replace ill-formed bytes.
jstring leafString(JNIEnv* env, std::string_view name, std::vector<jchar>& units) {
    if (std::all_of(name.begin(), name.end(), [](unsigned char c) { return c < 0x80; }))
        return env->NewStringUTF(name.data());  // d_name is NUL terminated
    units.clear();
    units.reserve(name.size());
    for (size_t i = 0; i < name.size();) {
        const auto first = static_cast<unsigned char>(name[i++]);
        std::uint32_t c = first;
        if (first >= 0x80) {
            c = 0xfffd;
            const unsigned n = first < 0xc0 ? 0 : first < 0xe0 ? 2 : first < 0xf0 ? 3 :
                               first <= 0xf4 ? 4 : 0;
            if (n && name.size() - i >= n - 1) {
                std::uint32_t value = first & (0x7fu >> n);
                unsigned j = 0;
                for (; j < n - 1; ++j) {
                    const auto tail = static_cast<unsigned char>(name[i + j]);
                    if ((tail & 0xc0) != 0x80) break;
                    value = (value << 6) | (tail & 0x3f);
                }
                const std::uint32_t minValue = n == 2 ? 0x80 : n == 3 ? 0x800 : 0x10000;
                if (j == n - 1 && value <= 0x10ffff &&
                    (value >= minValue || (n == 2 && value == 0))) {
                    c = value;
                    i += j;
                }
            }
        }
        if (c > 0xffff) {
            c -= 0x10000;
            units.push_back(static_cast<jchar>(0xd800 + (c >> 10)));
            c = 0xdc00 + (c & 0x3ff);
        }
        units.push_back(static_cast<jchar>(c));
    }
    return env->NewString(units.data(), static_cast<jsize>(units.size()));
}

bool emit(JNIEnv* env, jobject folder, jmethodID method, std::string_view name, char type,
          const struct stat* info, std::vector<jchar>& units) {
    jstring leaf = leafString(env, name, units);
    if (!leaf) return false;
    jvalue args[4]{};
    args[0].c = static_cast<jchar>(type);
    args[1].i = info ? static_cast<jint>(info->st_mtime) : 0;
    args[2].j = info ? static_cast<jlong>(info->st_size) : 0;
    args[3].l = leaf;
    env->CallVoidMethodA(folder, method, args);
    const bool ok = !env->ExceptionCheck();
    if (!ok) env->ExceptionClear();
    env->DeleteLocalRef(leaf);
    return ok;
}

enum class Kind { unknown, directory, regular, symlink, other };

Kind entryKind(const dirent& entry) {
#ifdef DT_UNKNOWN
    switch (entry.d_type) {
        case DT_UNKNOWN: return Kind::unknown;
        case DT_DIR: return Kind::directory;
        case DT_REG: return Kind::regular;
        case DT_LNK: return Kind::symlink;
        default: return Kind::other;
    }
#else
    (void)entry;
    return Kind::unknown;
#endif
}

bool visible(std::string_view name, jint flags) {
    return !name.empty() && (name.front() != '.' ||
           ((flags & kIncludeHidden) && name != "." && name != ".."));
}

struct CloseDirectory {
    void operator()(DIR* dir) const { ::closedir(dir); }
};

jint scan(JNIEnv* env, jint handle, jobject folder, jint flags, bool foldersOnly) {
    const auto scanner = scanners.get(handle);
    if (!scanner) return -1;
    jint failure = -2;
    try {
        std::string path;
        {
            jstring value = qpic::fileGetPath(env, folder);
            if (env->ExceptionCheck() || !value) return -2;
            qpic::UtfChars text(env, value);
            if (!text.get() || !*text.get()) return -2;
            path.assign(text.get());
        }
        if (path.back() != '/') path.push_back('/');
        const size_t base = path.size();
        bool resolveUnknown = false;
        if (!foldersOnly) {
            if (flags & kCheckNoMedia) {
                path.append(".nomedia");
                if (::access(path.c_str(), F_OK) == 0) return -3;
                path.resize(base);
            }
            // ARM 1416e..141ac / x86 1548d..15500: compare only the
            // shorter byte length. An ancestor of the root also matches.
            const auto root = qpic::storageRoot();
            const size_t n = std::min(base, root.size());
            resolveUnknown = path.compare(0, n, root, 0, n) != 0;
        }
        std::unique_ptr<DIR, CloseDirectory> dir(::opendir(path.c_str()));
        if (!dir) return foldersOnly ? -3 : -4;
        failure = foldersOnly ? -4 : -5;
        const bool canCall = acceptsReceiver(env, *scanner, folder);
        if (env->ExceptionCheck()) return failure;
        const bool includeDirs = (flags & kIncludeDirs) != 0;
        const bool metadata = (flags & kMetadata) != 0;
        std::uint64_t enumerated = 0;
        jint count = 0;
        std::vector<jchar> units;
        while (const auto* entry = ::readdir(dir.get())) {
            if (!foldersOnly && includeDirs && ++enumerated % 300 == 0 &&
                scanner->cancelled.load(std::memory_order_relaxed)) return -5;

            const std::string_view name(entry->d_name);
            Kind kind = entryKind(*entry);
            struct stat info{};
            bool haveStat = false;
            auto statChild = [&] {
                path.resize(base);
                path.append(name.data(), name.size());
                haveStat = ::stat(path.c_str(), &info) == 0;
                return haveStat;
            };
            if (foldersOnly) {
                if (kind == Kind::symlink || kind == Kind::unknown) {
                    if (!statChild() || !S_ISDIR(info.st_mode)) continue;
                    kind = Kind::directory;
                }
                if (kind != Kind::directory || !visible(name, flags)) continue;
            } else {
                if (!visible(name, flags)) continue;
                if (kind == Kind::unknown && resolveUnknown && statChild()) {
                    if (S_ISDIR(info.st_mode)) kind = Kind::directory;
                    else if (S_ISREG(info.st_mode)) kind = Kind::regular;
                }
            }

            char type;
            if (kind == Kind::directory) {
                if (!foldersOnly && !includeDirs) continue;
                type = 'D';
            } else if (kind == Kind::regular || kind == Kind::unknown) {
                type = classify(*scanner, name);
                if (!type) continue;
            } else {
                continue;  // picture scans do not follow known symlinks
            }
            if (metadata && !haveStat && kind != Kind::unknown) statChild();
            // Unknown storage entries can reach the callback without a stat.
            // Do not reuse uninitialized or previous-entry metadata.
            if (!canCall || !emit(env, folder, scanner->method, name, type,
                                  metadata && haveStat ? &info : nullptr, units)) return failure;
            if ((foldersOnly || type != 'D') && count < std::numeric_limits<jint>::max()) ++count;
        }
        // The enumeration count includes ".", "..", hidden and unmatched names.
        if (!foldersOnly && !count && (!includeDirs || enumerated < 2)) return -6;
        return count;
    } catch (const std::exception&) {
        return failure;
    }
}

}  // namespace

extern "C" JNIEXPORT jint JNICALL QPIC(fsCreateScanner)(JNIEnv* env, jclass, jobject reflected) {
    jclass owner = nullptr;
    const auto method = callbackMethod(env, reflected, owner);
    if (!method) return 0;
    jweak weak = env->NewWeakGlobalRef(owner);
    if (!weak) return 0;
    jint handle = 0;
    try {
        handle = scanners.add(std::make_shared<Scanner>(method, weak));
    } catch (const std::bad_alloc&) {}
    if (!handle) env->DeleteWeakGlobalRef(weak);
    return handle;
}

extern "C" JNIEXPORT void JNICALL QPIC(fsDestroyScanner)(JNIEnv* env, jclass, jint handle) {
    const auto scanner = scanners.get(handle);
    if (!scanner) return;
    scanners.erase(handle);
    std::lock_guard<std::mutex> lock(scanner->mutex);
    if (scanner->owner) env->DeleteWeakGlobalRef(scanner->owner);
    scanner->owner = nullptr;
}

extern "C" JNIEXPORT void JNICALL QPIC(fsInitExtensions)(JNIEnv* env, jclass, jint handle,
                                                         jstring configuration) {
    const auto scanner = scanners.get(handle);
    if (!scanner) return;
    std::lock_guard<std::mutex> lock(scanner->mutex);
    scanner->extensions.clear();
    qpic::UtfChars text(env, configuration);
    if (!text.get()) return;
    try {
        parseExtensions(scanner->extensions, text.get());
    } catch (const std::bad_alloc&) {
        scanner->extensions.clear();
    }
}

extern "C" JNIEXPORT void JNICALL QPIC(fsCancelScan)(JNIEnv*, jclass, jint handle, jboolean cancel) {
    if (auto scanner = scanners.get(handle))
        scanner->cancelled.store(cancel != JNI_FALSE, std::memory_order_relaxed);
}

extern "C" JNIEXPORT jint JNICALL QPIC(fsScanFolders)(JNIEnv* env, jclass, jint handle,
                                                       jobject folder, jint flags) {
    return scan(env, handle, folder, flags, true);
}

extern "C" JNIEXPORT jint JNICALL QPIC(fsScanPictures)(JNIEnv* env, jclass, jint handle,
                                                        jobject folder, jint flags) {
    return scan(env, handle, folder, flags, false);
}
