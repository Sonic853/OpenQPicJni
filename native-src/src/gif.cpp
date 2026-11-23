#include "qpic_jni.hpp"
#include "gif_codec.hpp"

#include <cerrno>
#include <dlfcn.h>
#include <new>
#include <sys/stat.h>
#include <unistd.h>

#ifdef __ANDROID__
#include <android/bitmap.h>
#endif

namespace {
using qpic::gif::Byte;
using qpic::gif::Color;
using qpic::gif::Image;
using qpic::gif::Surface;
static_assert(sizeof(jint) == sizeof(Color), "GIF pixels occupy one Java int");

struct IndexBuffer {
    explicit IndexBuffer(std::size_t n) : indices(n) {}
    std::vector<Byte> indices;
    std::mutex mutex;
};
qpic::Handles<Image> images;
qpic::Handles<IndexBuffer> buffers;

bool readAt(int fd, Byte* dest, std::size_t size, std::size_t offset) {
    while (size) {
        ssize_t n = ::pread(fd, dest, size, static_cast<off_t>(offset));
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return false;
        std::size_t used = static_cast<std::size_t>(n);
        dest += used;
        offset += used;
        size -= used;
    }
    return true;
}

off_t fileLength(int fd) {
    struct stat st{};
    if (fd < 0 || ::fstat(fd, &st) != 0) return -1;
    if (st.st_size > 0 || S_ISREG(st.st_mode)) return st.st_size;
    // Some provider descriptors support seeking but don't advertise st_size.
    off_t pos = ::lseek(fd, 0, SEEK_CUR);
    if (pos < 0) return -1;
    off_t length = ::lseek(fd, 0, SEEK_END);
    return ::lseek(fd, pos, SEEK_SET) == pos ? length : -1;
}

// The original maps the entire file starting at byte zero and restores the fd
// position. A bounded snapshot gives the same lifetime after close(fd); on
// regular files pread leaves even a shared open-file-description undisturbed.
std::shared_ptr<Image> openFd(int fd, bool bitmapOrder) {
    off_t length = fileLength(fd);
    Byte header[13];
    if (length < static_cast<off_t>(sizeof(header)) ||
        static_cast<std::uint64_t>(length) > qpic::gif::maxFileBytes ||
        !readAt(fd, header, sizeof(header), 0) || !qpic::gif::validHeader(header, sizeof(header)))
        return {};
    std::vector<Byte> data(static_cast<std::size_t>(length));
    std::memcpy(data.data(), header, sizeof(header));
    if (!readAt(fd, data.data() + sizeof(header), data.size() - sizeof(header), sizeof(header)))
        return {};
    return Image::open(std::move(data), bitmapOrder);
}

#ifdef __ANDROID__
using BitmapInfo = AndroidBitmapInfo;
constexpr auto rgba8888 = ANDROID_BITMAP_FORMAT_RGBA_8888;
#else
// The stable public AndroidBitmapInfo ABI. A Linux/JVM build does not need
// Android headers or a hard dependency on libjnigraphics for gifDrawFrame2.
struct BitmapInfo {
    std::uint32_t width, height, stride;
    std::int32_t format;
    std::uint32_t flags;
};
constexpr int rgba8888 = 1;
#endif

struct BitmapApi {
    using GetInfo = int (*)(JNIEnv*, jobject, BitmapInfo*);
    using Lock = int (*)(JNIEnv*, jobject, void**);
    using Unlock = int (*)(JNIEnv*, jobject);

    void* library = ::dlopen("libjnigraphics.so", RTLD_LAZY | RTLD_LOCAL);
    GetInfo info = nullptr;
    Lock lock = nullptr;
    Unlock unlock = nullptr;
    BitmapApi() {
        if (library) {
            info = reinterpret_cast<GetInfo>(::dlsym(library, "AndroidBitmap_getInfo"));
            lock = reinterpret_cast<Lock>(::dlsym(library, "AndroidBitmap_lockPixels"));
            unlock = reinterpret_cast<Unlock>(::dlsym(library, "AndroidBitmap_unlockPixels"));
        }
    }
    ~BitmapApi() { if (library) ::dlclose(library); }
    bool ready() const { return info && lock && unlock; }
};

const BitmapApi& graphics() {
    static const BitmapApi api;
    return api;
}
} // namespace

jint qpic::initGif() {
    // The Java static initializer ignores this implementation detail. Report
    // readiness instead of returning a 32-bit fragment of unlockPixels' address.
    return graphics().ready() ? 1 : 0;
}

extern "C" JNIEXPORT jint JNICALL QPIC(gifOpenFD)(JNIEnv*, jclass, jint fd, jboolean bitmap) {
    try {
        return images.add(openFd(fd, bitmap != JNI_FALSE));
    } catch (const std::bad_alloc&) {
        return 0;
    }
}

extern "C" JNIEXPORT void JNICALL QPIC(gifClose)(JNIEnv*, jclass, jint id) {
    images.erase(id);
}

extern "C" JNIEXPORT jint JNICALL QPIC(gifAllocBuffer)(JNIEnv*, jclass, jint size) {
    if (size <= 0 || static_cast<std::size_t>(size) > qpic::gif::maxPixels) return 0;
    try {
        return buffers.add(std::make_shared<IndexBuffer>(static_cast<std::size_t>(size)));
    } catch (const std::bad_alloc&) {
        return 0;
    }
}

extern "C" JNIEXPORT void JNICALL QPIC(gifFreeBuffer)(JNIEnv*, jclass, jint id) {
    buffers.erase(id);
}

extern "C" JNIEXPORT jint JNICALL QPIC(gifGetImageWidth)(JNIEnv*, jclass, jint id) {
    auto image = images.get(id);
    return image ? image->width() : 0;
}

extern "C" JNIEXPORT jint JNICALL QPIC(gifGetImageHeight)(JNIEnv*, jclass, jint id) {
    auto image = images.get(id);
    return image ? image->height() : 0;
}

extern "C" JNIEXPORT jint JNICALL QPIC(gifGetFrameCount)(JNIEnv*, jclass, jint id) {
    auto image = images.get(id);
    return image ? image->count() : 0;
}

extern "C" JNIEXPORT jint JNICALL QPIC(gifGetDuration)(JNIEnv*, jclass, jint id) {
    auto image = images.get(id);
    return image ? static_cast<jint>(image->duration()) : 0;
}

extern "C" JNIEXPORT void JNICALL QPIC(gifSetBkColor)(JNIEnv*, jclass, jint id, jint color) {
    if (auto image = images.get(id)) image->setBackground(static_cast<Color>(color));
}

extern "C" JNIEXPORT jint JNICALL QPIC(gifDecodeFrame)(JNIEnv*, jclass, jint id,
                                                       jint number, jint bufferId) {
    auto image = images.get(id);
    auto buffer = buffers.get(bufferId);
    if (!image || !buffer) return 0;
    std::lock_guard<std::mutex> guard(buffer->mutex);
    return image->decode(number, buffer->indices.data(), buffer->indices.size());
}

extern "C" JNIEXPORT jboolean JNICALL QPIC(gifDrawFrame2)(JNIEnv* env, jclass, jint id, jint number,
                                                         jint bufferId, jintArray pixels, jint sample) {
    auto image = images.get(id);
    auto buffer = buffers.get(bufferId);
    int w, h;
    if (!image || !buffer || !pixels || number < 0 || number >= image->count() ||
        !image->sampledSize(sample, w, h) || std::int64_t(w) * h > env->GetArrayLength(pixels))
        return JNI_FALSE;
    std::lock_guard<std::mutex> guard(buffer->mutex);
    void* data = env->GetPrimitiveArrayCritical(pixels, nullptr);
    if (!data) return JNI_FALSE;
    Surface dst{static_cast<Byte*>(data), std::size_t(w), std::size_t(h), std::size_t(w) * sizeof(jint)};
    bool drawn = image->draw(number, buffer->indices.data(), buffer->indices.size(), dst, sample);
    env->ReleasePrimitiveArrayCritical(pixels, data, 0);
    return drawn ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jboolean JNICALL QPIC(gifDrawFrame)(JNIEnv* env, jclass, jint id, jint number,
                                                        jint bufferId, jobject bitmap) {
    auto image = images.get(id);
    auto buffer = buffers.get(bufferId);
    if (!image || !buffer || !bitmap || number < 0 || number >= image->count()) return JNI_FALSE;
    const BitmapApi& api = graphics();
    BitmapInfo info{};
    if (!api.ready() || api.info(env, bitmap, &info) != 0 || info.format != rgba8888 || !info.width)
        return JNI_FALSE;
    int sample = static_cast<int>(static_cast<unsigned>(image->width()) / info.width);
    std::lock_guard<std::mutex> guard(buffer->mutex);
    void* data = nullptr;
    if (api.lock(env, bitmap, &data) != 0) return JNI_FALSE;
    Surface dst{static_cast<Byte*>(data), info.width, info.height, info.stride};
    bool drawn = image->draw(number, buffer->indices.data(), buffer->indices.size(), dst, sample);
    api.unlock(env, bitmap);
    return drawn ? JNI_TRUE : JNI_FALSE;
}
