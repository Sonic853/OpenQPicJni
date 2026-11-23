#if !defined(__ANDROID__) && !defined(_FILE_OFFSET_BITS)
#define _FILE_OFFSET_BITS 64
#endif
#include "qpic_jni.hpp"

#include <array>
#include <cstdint>
#include <cstring>
#include <string_view>

#include <fcntl.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>
#ifdef __linux__
#include <sys/vfs.h>
#else
#include <sys/statvfs.h>
#endif

namespace {

bool statPath(JNIEnv* env, jstring path, struct stat& info) {
    if (!path) return false;
    qpic::UtfChars text(env, path);
    return text.get() && ::stat(text.get(), &info) == 0;
}

// x86 16060 / ARM 14428: a short write fails the whole call. A read error,
// like EOF, returns whether any complete chunk was written before it.
bool copyContents(int source, int destination) {
    char data[8192];
    bool copied = false;
    for (;;) {
        const ssize_t n = ::read(source, data, sizeof(data));
        if (n <= 0) return copied;
        if (::write(destination, data, static_cast<size_t>(n)) != n) return false;
        copied = true;
    }
}

bool hasNoMedia(const char* path) {
    // Both binaries reject *input* lengths above 0x403 bytes. Reserve the
    // slash, marker and terminator in addition to that input allowance.
    constexpr size_t limit = 0x403;
    constexpr char marker[] = ".nomedia";
    if (!path) return false;
    size_t end = ::strnlen(path, limit + 1);
    if (!end || end > limit) return false;
    std::array<char, limit + 1 + sizeof(marker)> probe;
    std::memcpy(probe.data(), path, end + 1);
    auto checkMarker = [&](size_t offset) {
        std::memcpy(probe.data() + offset, marker, sizeof(marker));
        return ::access(probe.data(), F_OK) == 0;
    };

    struct stat info{};
    if (::stat(path, &info) == 0 && S_ISDIR(info.st_mode)) {
        if (path[end - 1] != '/') probe[end++] = '/';
        if (checkMarker(end)) return true;
        --end;  // exclude the directory's own trailing slash
    }
    // Walk the supplied spelling, even for a nonexistent leaf. A relative
    // leaf with no slash has no implicit "./" ancestor in this protocol.
    while (end > 0) {
        const size_t slash = std::string_view(path, end).rfind('/');
        if (slash == std::string_view::npos) break;
        if (checkMarker(slash + 1)) return true;
        if (slash <= 1) break;
        end = slash - 1;  // next backwards search starts at slash - 2
    }
    return false;
}

}  // namespace

extern "C" JNIEXPORT jlong JNICALL QPIC(fuGetFileSize)(JNIEnv* env, jclass, jstring path) {
    struct stat info{};
    return statPath(env, path, info) ? static_cast<jlong>(info.st_size) : 0;
}

extern "C" JNIEXPORT jint JNICALL QPIC(fuGetFileTime)(JNIEnv* env, jclass, jstring path) {
    struct stat info{};
    return statPath(env, path, info) ? static_cast<jint>(info.st_mtime) : 0;
}

extern "C" JNIEXPORT jlong JNICALL QPIC(fuGetAvailBytes)(JNIEnv* env, jclass, jstring path) {
    if (!path) return 0;
    qpic::UtfChars text(env, path);
    if (!text.get()) return 0;
#ifdef __linux__
    struct statfs info{};
    if (::statfs(text.get(), &info) != 0) return 0;
    const auto blockSize = info.f_bsize;
#else
    struct statvfs info{};
    if (::statvfs(text.get(), &info) != 0) return 0;
    const auto blockSize = info.f_frsize ? info.f_frsize : info.f_bsize;
#endif
    return static_cast<jlong>(static_cast<std::uint64_t>(blockSize) * info.f_bavail);
}

extern "C" JNIEXPORT jboolean JNICALL QPIC(fuHasNoMedia)(JNIEnv* env, jclass, jstring path) {
    if (!path) return JNI_FALSE;
    qpic::UtfChars text(env, path);
    return hasNoMedia(text.get()) ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jboolean JNICALL QPIC(fuCopyFD)(JNIEnv*, jclass, jint source, jint destination) {
    if (source == -1 || destination == -1) return JNI_FALSE;  // do not advance the other fd
    return copyContents(source, destination) ? JNI_TRUE : JNI_FALSE;
}

// Inferred JNI signatures: these two exports have no declaration in the DEX.
extern "C" JNIEXPORT jboolean JNICALL QPIC(fuCopyFile)(JNIEnv* env, jclass, jstring source,
                                                       jstring destination) {
    if (!source || !destination) return JNI_FALSE;
    int in, out;
    {
        qpic::UtfChars src(env, source);
        if (!src.get()) return JNI_FALSE;
        qpic::UtfChars dst(env, destination);
        if (!dst.get()) return JNI_FALSE;
        in = ::open(src.get(), O_RDONLY);
        // Independent opens; do not truncate a longer existing destination.
        // The original supplies no reliable creation mode; use owner-only.
        out = ::open(dst.get(), O_WRONLY | O_CREAT, S_IRUSR | S_IWUSR);
    }
    const bool copied = in >= 0 && out >= 0 && copyContents(in, out);
    if (out >= 0) ::close(out);
    if (in >= 0) ::close(in);
    return copied ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jboolean JNICALL QPIC(fuSocketPair)(JNIEnv* env, jclass, jintArray output) {
    if (!output || env->GetArrayLength(output) < 2) return JNI_FALSE;
    int fds[2];
    if (::socketpair(AF_UNIX, SOCK_STREAM, 0, fds) != 0) return JNI_FALSE;
    const jint pair[] = {static_cast<jint>(fds[0]), static_cast<jint>(fds[1])};
    env->SetIntArrayRegion(output, 0, 2, pair);
    if (!env->ExceptionCheck()) return JNI_TRUE;  // ownership passes to Java
    ::close(fds[0]);
    ::close(fds[1]);
    return JNI_FALSE;
}
