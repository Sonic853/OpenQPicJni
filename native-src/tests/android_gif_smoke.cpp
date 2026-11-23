// Link against the release SO. This exercises the Android loader and actual JNI
// exports without requiring ART; only the three int[] accessors are test doubles.
#include "../src/qpic_jni.hpp"
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <unistd.h>
#include <vector>

extern "C" {
jint QPIC(gifOpenFD)(JNIEnv*, jclass, jint, jboolean);
void QPIC(gifClose)(JNIEnv*, jclass, jint);
jint QPIC(gifGetImageWidth)(JNIEnv*, jclass, jint);
jint QPIC(gifGetImageHeight)(JNIEnv*, jclass, jint);
jint QPIC(gifAllocBuffer)(JNIEnv*, jclass, jint);
void QPIC(gifFreeBuffer)(JNIEnv*, jclass, jint);
jint QPIC(gifDecodeFrame)(JNIEnv*, jclass, jint, jint, jint);
jboolean QPIC(gifDrawFrame2)(JNIEnv*, jclass, jint, jint, jint, jintArray, jint);
}

namespace {
struct Pixels : _jintArray { std::vector<jint> values; };
void check(bool pass, const char* what) {
    if (!pass) { std::fprintf(stderr, "android_gif_smoke: %s\n", what); std::exit(1); }
}
}

int main(int argc, char** argv) {
    check(argc == 3 || argc == 4, "usage: android_gif_smoke image.gif source.rgb [expected-page-bytes]");
    const long page = ::sysconf(_SC_PAGESIZE);
    if (argc == 4) check(page == std::strtol(argv[3], nullptr, 10), "unexpected kernel page size");
    JNINativeInterface table{};
    table.GetArrayLength = [](JNIEnv*, jarray a) { return static_cast<jsize>(static_cast<Pixels*>(a)->values.size()); };
    table.GetPrimitiveArrayCritical = [](JNIEnv*, jarray a, jboolean*) -> void* {
        return static_cast<Pixels*>(a)->values.data();
    };
    table.ReleasePrimitiveArrayCritical = [](JNIEnv*, jarray, void*, jint) {};
    JNIEnv env{&table};
    unsigned compared = 0;
    for (bool bitmapOrder : {false, true}) {
        int fd = ::open(argv[1], O_RDONLY);
        check(fd >= 0 && ::lseek(fd, 3, SEEK_SET) == 3, "open fixture");
        jint h = QPIC(gifOpenFD)(&env, nullptr, fd, bitmapOrder);
        check(h && ::lseek(fd, 0, SEEK_CUR) == 3, "GIF open/FD offset");
        ::close(fd);
        int w = QPIC(gifGetImageWidth)(&env, nullptr, h), height = QPIC(gifGetImageHeight)(&env, nullptr, h);
        check(w == 195 && height == 103, "expected gif_jvm.java --fixture");
        std::vector<unsigned char> rgb(std::size_t(w)*height*3);
        std::FILE* f = std::fopen(argv[2], "rb");
        check(f && std::fread(rgb.data(), 1, rgb.size(), f) == rgb.size() && std::fgetc(f) == EOF, "reference RGB");
        std::fclose(f);
        jint b = QPIC(gifAllocBuffer)(&env, nullptr, w*height);
        check(b && QPIC(gifDecodeFrame)(&env, nullptr, h, 0, b) == 100, "decode");
        for (int sample : {1, 2, 4, 8}) {
            int cols = w/sample, rows = height/sample;
            Pixels canvas;
            canvas.values.assign(cols*rows+1, 123);
            check(QPIC(gifDrawFrame2)(&env, nullptr, h, 0, b, &canvas, sample), "draw");
            for (int y = 0; y < rows; ++y) for (int x = 0; x < cols; ++x) {
                const auto* p = rgb.data() + 3*((y*sample+sample-1)*w + x*sample+sample-1);
                std::uint32_t packed = 0xff000000u | (p[1] << 8) |
                    (bitmapOrder ? (p[2] << 16) | p[0] : (p[0] << 16) | p[2]);
                check(std::uint32_t(canvas.values[y*cols+x]) == packed, "pixel vs independent RGB");
                ++compared;
            }
            check(canvas.values.back() == 123, "array tail");
        }
        QPIC(gifFreeBuffer)(&env, nullptr, b);
        QPIC(gifClose)(&env, nullptr, h);
    }
    std::printf("android_gif_smoke: PASS (%u pixels, kernel page size %ld bytes)\n", compared, page);
}
