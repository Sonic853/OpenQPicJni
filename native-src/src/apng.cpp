#include "qpic_jni.hpp"
#include "image_io.hpp"

#include <cstdint>
#include <cstring>
#include <fcntl.h>
#include <vector>
#include <zlib.h>

namespace {
using Byte = std::uint8_t;
using qpic::readAt;

constexpr Byte signature[]{137, 'P', 'N', 'G', 13, 10, 26, 10};
constexpr unsigned headerSize = 33;
constexpr unsigned chunkOverhead = 12;
constexpr unsigned maxFileBytes = 256u * 1024 * 1024;
constexpr unsigned maxFrameBytes = 32u * 1024 * 1024;
constexpr unsigned maxColorBytes = 4u * 1024 * 1024;
constexpr unsigned maxPixels = 64u * 1024 * 1024;
constexpr unsigned maxFrames = 65536;
constexpr unsigned maxChunks = 1024 * 1024;

constexpr std::uint32_t be32(const Byte* data) {
    return (std::uint32_t(data[0]) << 24) | (std::uint32_t(data[1]) << 16) |
           (std::uint32_t(data[2]) << 8) | data[3];
}

constexpr std::uint32_t tag(const char (&name)[5]) {
    return (std::uint32_t(name[0]) << 24) | (std::uint32_t(name[1]) << 16) |
           (std::uint32_t(name[2]) << 8) | std::uint32_t(name[3]);
}

void write32(Byte* out, std::uint32_t value) {
    out[0] = Byte(value >> 24);
    out[1] = Byte(value >> 16);
    out[2] = Byte(value >> 8);
    out[3] = Byte(value);
}

struct Chunk {
    std::uint32_t kind, size, body;
};

class PngReader {
public:
    explicit PngReader(int fd) : fd(fd) {}

    bool start(Byte (&header)[headerSize]) {
        const auto length = qpic::fileLength(fd);
        if (length < static_cast<off_t>(headerSize) || static_cast<std::uint64_t>(length) > maxFileBytes ||
            !readAt(fd, header, headerSize, 0) || std::memcmp(header, signature, sizeof(signature)) ||
            be32(header + 8) != 13 || be32(header + 12) != tag("IHDR") ||
            crc32(0, header + 12, 17) != be32(header + 29)) return false;
        const auto w = be32(header + 16), h = be32(header + 20);
        if (!w || !h || std::uint64_t(w) * h > maxPixels) return false;
        size = static_cast<std::uint32_t>(length);
        return true;
    }

    bool next(Chunk& chunk) {
        Byte header[8];
        if (++chunks > maxChunks || size - offset < chunkOverhead ||
            !readAt(fd, header, sizeof(header), offset)) return false;
        chunk = {be32(header + 4), be32(header), offset + 8};
        if (chunk.size > size - offset - chunkOverhead) return false;
        offset += chunk.size + chunkOverhead;
        return true;
    }

    template<unsigned N>
    bool control(const Chunk& chunk, Byte (&data)[N]) {
        static_assert(N >= 4, "control payload and CRC");
        if (chunk.size != N - 4 || !readAt(fd, data, N, chunk.body)) return false;
        Byte kind[4];
        write32(kind, chunk.kind);
        return crc32(crc32(0, kind, 4), data, N - 4) == be32(data + N - 4);
    }

private:
    const int fd;
    std::uint32_t size = 0, offset = headerSize, chunks = 0;
};

bool colorChunk(std::uint32_t kind) {
    switch (kind) {
        case tag("PLTE"): case tag("tRNS"): case tag("cHRM"): case tag("gAMA"):
        case tag("sRGB"): case tag("iCCP"): case tag("cICP"): case tag("sBIT"):
        case tag("mDCV"): case tag("cLLI"):
            return true;
        default:
            return false;
    }
}

struct Frame {
    std::uint32_t width, height, x, y;
    int delay, dispose, blend;
    std::uint32_t firstChunk, chunkCount = 0, packedBytes = 0;
    bool usesDefault;
};

struct Animation {
    explicit Animation(int source) : fd(::fcntl(source, F_DUPFD_CLOEXEC, 0)) {}
    ~Animation() { if (fd >= 0) ::close(fd); }
    Animation(const Animation&) = delete;
    Animation& operator=(const Animation&) = delete;

    const int fd;
    std::uint32_t width = 0, height = 0, plays = 0;
    std::vector<Frame> frames;
    std::vector<Chunk> dataChunks;
    std::vector<Byte> pngPrefix;

    bool addFrame(PngReader& reader, const Chunk& chunk, bool beforeIdat, std::uint32_t sequence) {
        Byte data[30];
        if (!reader.control(chunk, data) || be32(data) != sequence ||
            (!frames.empty() && !frames.back().chunkCount) || (beforeIdat && !frames.empty())) return false;
        const auto w = be32(data + 4), h = be32(data + 8), x = be32(data + 12), y = be32(data + 16);
        if (!w || !h || w > width || h > height || x > width - w || y > height - h ||
            data[24] > 2 || data[25] > 1 || (beforeIdat && (w != width || h != height))) return false;
        const int numerator = data[20] * 256 + data[21];
        const int denominator = data[22] * 256 + data[23];
        const int delay = numerator * 1000 / (denominator ? denominator : 100);
        frames.push_back({w, h, x, y, delay, data[24], data[25],
                          static_cast<std::uint32_t>(dataChunks.size()), 0, 0, beforeIdat});
        return true;
    }

    bool addData(const Chunk& chunk, unsigned skip) {
        Frame& frame = frames.back();
        const auto bytes = chunk.size - skip + chunkOverhead;
        if (bytes > maxFrameBytes - frame.packedBytes) return false;
        dataChunks.push_back(chunk);
        ++frame.chunkCount;
        frame.packedBytes += bytes;
        return true;
    }

    bool index() {
        PngReader reader(fd);
        Byte header[headerSize];
        if (!reader.start(header)) return false;
        width = be32(header + 16);
        height = be32(header + 20);
        bool seenIdat = false;
        std::uint32_t declared = 0, sequence = 0, previous = tag("IHDR"), prefixBytes = headerSize;
        std::vector<Chunk> colors;
        for (Chunk chunk; reader.next(chunk); previous = chunk.kind) {
            if (chunk.kind == tag("acTL")) {
                Byte data[12];
                if (declared || seenIdat || !reader.control(chunk, data)) return false;
                declared = be32(data);
                plays = be32(data + 4);
                if (!declared || declared > maxFrames) return false;
            } else if (chunk.kind == tag("fcTL")) {
                if (frames.size() >= declared || !addFrame(reader, chunk, !seenIdat, sequence++)) return false;
            } else if (chunk.kind == tag("IDAT")) {
                if (!declared || (seenIdat && previous != tag("IDAT"))) return false;
                seenIdat = true;
                if (!frames.empty() && (!frames.back().usesDefault || !addData(chunk, 0))) return false;
            } else if (chunk.kind == tag("fdAT")) {
                Byte number[4];
                if (!seenIdat || frames.empty() || frames.back().usesDefault || chunk.size < sizeof(number) ||
                    !readAt(fd, number, sizeof(number), chunk.body) || be32(number) != sequence++ ||
                    !addData(chunk, sizeof(number))) return false;
            } else if (chunk.kind == tag("IEND")) {
                Byte crc[4];
                if (!seenIdat || frames.empty() || frames.size() != declared || !frames.back().chunkCount ||
                    !reader.control(chunk, crc)) return false;
                pngPrefix.resize(prefixBytes);
                std::memcpy(pngPrefix.data(), header, sizeof(header));
                Byte* out = pngPrefix.data() + headerSize;
                for (const Chunk& color : colors) {
                    const auto size = color.size + chunkOverhead;
                    if (!readAt(fd, out, size, color.body - 8)) return false;
                    out += size;
                }
                return true;
            } else if (colorChunk(chunk.kind)) {
                const auto size = chunk.size + chunkOverhead;
                if (seenIdat || size > maxColorBytes - (prefixBytes - headerSize)) return false;
                colors.push_back(chunk);
                prefixBytes += size;
            } else if (!(chunk.kind & 0x20000000)) {
                return false; // Unknown critical PNG chunk.
            }
        }
        return false;
    }

    // Keep the original PNG color information and interlace mode. fdAT payloads
    // are already PNG scanlines, with a sequence number in front of each chunk.
    bool framePng(const Frame& frame, std::vector<Byte>& png) const {
        png.resize(pngPrefix.size() + frame.packedBytes + chunkOverhead);
        std::memcpy(png.data(), pngPrefix.data(), pngPrefix.size());
        write32(png.data() + 16, frame.width);
        write32(png.data() + 20, frame.height);
        write32(png.data() + 29, crc32(0, png.data() + 12, 17));
        Byte* out = png.data() + pngPrefix.size();
        const unsigned skip = frame.usesDefault ? 0 : 4;
        for (unsigned i = 0; i < frame.chunkCount; ++i) {
            const Chunk& part = dataChunks[frame.firstChunk + i];
            const unsigned size = part.size - skip;
            write32(out, size);
            write32(out + 4, tag("IDAT"));
            if (!readAt(fd, out + 8, size + 4, part.body + skip)) return false;
            const auto idatCrc = crc32(0, out + 4, size + 4);
            auto originalCrc = idatCrc;
            if (skip) {
                Byte prefix[8];
                write32(prefix, tag("fdAT"));
                if (!readAt(fd, prefix + 4, 4, part.body)) return false;
                originalCrc = crc32(crc32(0, prefix, 8), out + 8, size);
            }
            if (originalCrc != be32(out + 8 + size)) return false;
            write32(out + 8 + size, idatCrc);
            out += size + chunkOverhead;
        }
        write32(out, 0);
        write32(out + 4, tag("IEND"));
        write32(out + 8, crc32(0, out + 4, 4));
        return true;
    }
};

qpic::Handles<Animation> images;
} // namespace

extern "C" JNIEXPORT jboolean JNICALL QPIC(apngHasAnimation)(JNIEnv*, jclass, jint fd) {
    PngReader reader(fd);
    Byte header[headerSize];
    if (!reader.start(header)) return JNI_FALSE;
    for (Chunk chunk; reader.next(chunk) && chunk.kind != tag("IDAT");) {
        if (chunk.kind == tag("acTL")) {
            Byte data[12];
            return reader.control(chunk, data) && be32(data) > 0 && be32(data) <= maxFrames;
        }
        if (chunk.kind == tag("IEND")) break;
    }
    return JNI_FALSE;
}

extern "C" JNIEXPORT jint JNICALL QPIC(apngOpenFD)(JNIEnv* env, jclass, jint fd, jintArray info) {
    if (!info || env->GetArrayLength(info) < 4) return 0;
    try {
        auto image = std::make_shared<Animation>(fd);
        if (!image->index()) return 0;
        const jint values[]{jint(image->width), jint(image->height), jint(image->frames.size()), jint(image->plays)};
        env->SetIntArrayRegion(info, 0, 4, values);
        if (env->ExceptionCheck()) return 0;
        return images.add(std::move(image));
    } catch (const std::bad_alloc&) {
        return 0;
    }
}

extern "C" JNIEXPORT jbyteArray JNICALL QPIC(apngReadFrame)(JNIEnv* env, jclass, jint id, jint number, jintArray info) {
    auto image = images.get(id);
    if (!image || number < 0 || std::size_t(number) >= image->frames.size() ||
        !info || env->GetArrayLength(info) < 7) return nullptr;
    try {
        std::vector<Byte> png;
        const Frame& frame = image->frames[number];
        if (!image->framePng(frame, png)) return nullptr;
        jbyteArray data = env->NewByteArray(static_cast<jsize>(png.size()));
        if (!data) return nullptr;
        env->SetByteArrayRegion(data, 0, static_cast<jsize>(png.size()), reinterpret_cast<const jbyte*>(png.data()));
        if (env->ExceptionCheck()) return nullptr;
        const jint values[]{jint(frame.x), jint(frame.y), jint(frame.width), jint(frame.height),
                            frame.delay, frame.dispose, frame.blend};
        env->SetIntArrayRegion(info, 0, 7, values);
        return data;
    } catch (const std::bad_alloc&) {
        return nullptr;
    }
}

extern "C" JNIEXPORT void JNICALL QPIC(apngClose)(JNIEnv*, jclass, jint id) {
    images.erase(id);
}
