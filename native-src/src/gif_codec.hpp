#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <memory>
#include <mutex>
#include <utility>
#include <vector>

// Private implementation shared by the JNI entry points and the standalone pixel tests.
namespace qpic::gif {

using Byte = std::uint8_t;
using Color = std::uint32_t;

constexpr std::size_t maxFileBytes = 256u * 1024 * 1024;
constexpr std::size_t maxPixels = 64u * 1024 * 1024;
constexpr std::size_t maxFrames = 262144;
// Only offsets into the validated GIF snapshot are narrow (not pointers or fd positions).
using FileOffset = std::uint32_t;
static_assert(maxFileBytes <= std::numeric_limits<FileOffset>::max(), "GIF offsets must fit");

inline unsigned le16(const Byte* p) noexcept {
    return p[0] | (unsigned(p[1]) << 8);
}

inline bool validHeader(const Byte* p, std::size_t size) noexcept {
    if (size < 13 || (std::memcmp(p, "GIF87a", 6) && std::memcmp(p, "GIF89a", 6)))
        return false;
    unsigned w = le16(p + 6), h = le16(p + 8);
    return w != 0 && h != 0 && std::size_t(w) * h <= maxPixels;
}

class Cursor {
public:
    Cursor(const std::vector<Byte>& data, std::size_t start) : bytes(data), pos(start) {}
    FileOffset fileOffset() const noexcept { return static_cast<FileOffset>(pos); }
    const Byte* take(std::size_t n) noexcept {
        if (n > bytes.size() - pos) return nullptr;
        const Byte* p = bytes.data() + pos;
        pos += n;
        return p;
    }
    int byte() noexcept {
        const Byte* p = take(1);
        return p ? *p : -1;
    }
    // GetSubBlocksLen in both ABIs requires at least one nonempty sub-block.
    bool skipBlocks(int* repeats = nullptr) noexcept {
        bool any = false;
        for (;;) {
            int n = byte();
            if (n == 0) return any;
            if (n < 0) return false;
            const Byte* block = take(static_cast<unsigned>(n));
            if (!block) return false;
            if (repeats && n == 3 && block[0] == 1) {
                const int count = le16(block + 1);
                *repeats = count == 0 ? -1 : count;
                repeats = nullptr;
            }
            any = true;
        }
    }
private:
    const std::vector<Byte>& bytes;
    std::size_t pos;
};

// Bit positions run across GIF sub-block boundaries, including mid-code splits.
class BlockBits {
public:
    BlockBits(const Byte* begin, const Byte* end) : p(begin), end(end) {}
    int code(unsigned width) noexcept {
        while (bits < width) {
            if (remaining == 0) {
                if (p == end) return -1;
                remaining = *p++;
                if (!remaining || std::size_t(end - p) < remaining) return -1;
            }
            pool |= unsigned(*p++) << bits;
            bits += 8;
            --remaining;
        }
        int result = static_cast<int>(pool & ((1u << width) - 1));
        pool >>= width;
        bits -= width;
        return result;
    }
private:
    const Byte* p;
    const Byte* end;
    unsigned remaining = 0, pool = 0, bits = 0;
};

inline std::size_t decodeIndices(const Byte* begin, const Byte* end, Byte* out,
                                 std::size_t limit) noexcept {
    if (begin == end || *begin < 1 || *begin > 11) return 0;
    unsigned minimum = *begin++;
    BlockBits stream(begin, end);
    const int clear = 1 << minimum, stop = clear + 1, firstEntry = clear + 2;
    std::array<std::uint16_t, 4096> prefix;
    std::array<Byte, 4096> suffix, reverse;
    unsigned width = minimum + 1;
    int next = firstEntry, previous = -1;
    Byte first = 0;
    std::size_t written = 0;
    while (written < limit) {
        int code = stream.code(width);
        if (code < 0 || code == stop) break;
        if (code == clear) {
            next = firstEntry;
            width = minimum + 1;
            previous = -1;
            continue;
        }
        int link = code;
        std::size_t n = 0;
        if (link == next && previous >= 0) {
            // KwKwK: the entry being defined is previous + its own first byte.
            reverse[n++] = first;
            link = previous;
        } else if (link >= next) {
            break;
        }
        // Only entries in [firstEntry,next) have been defined since the last Clear.
        while (link >= firstEntry) {
            if (n >= reverse.size() - 1) return written;
            reverse[n++] = suffix[link];
            link = prefix[link];
        }
        first = static_cast<Byte>(link);
        reverse[n++] = first;
        if (previous >= 0 && next < (1 << width)) {
            prefix[next] = static_cast<std::uint16_t>(previous);
            suffix[next++] = first;
        }
        if (next == (1 << width) && width < 12) ++width;
        previous = code;
        while (n && written < limit) out[written++] = reverse[--n];
    }
    return written;
}

struct Rect {
    int x = 0, y = 0, w = 0, h = 0;
};

struct Palette {
    FileOffset offset = 0;
    unsigned size = 0;
};

struct Control {
    int delay = 100, disposal = 0, transparent = -1;
};

struct Frame {
    Rect rect;
    Control control;
    Palette localPalette; // size zero selects the image's shared global table
    FileOffset dataBegin = 0, dataEnd = 0;
    bool interlaced = false;
};
static_assert(sizeof(Frame) <= 48, "keep the frame index compact on 64-bit hosts");

struct Surface {
    Byte* data;
    std::size_t width, height, stride; // stride in bytes, padding belongs to the caller

    bool holds(unsigned w, unsigned h) const noexcept {
        const auto maxSize = std::numeric_limits<std::size_t>::max();
        return data && w && h && w <= width && h <= height && width <= maxSize / sizeof(Color) &&
               stride >= width * sizeof(Color) && stride <= maxSize / h;
    }
    Byte* row(int y) const noexcept { return data + std::size_t(y) * stride; }
};

class Image {
public:
    static std::shared_ptr<Image> open(std::vector<Byte> file, bool bitmapOrder) {
        if (file.size() > maxFileBytes || !validHeader(file.data(), file.size())) return {};
        std::shared_ptr<Image> image(new Image(std::move(file), bitmapOrder));
        if (!image->index()) return {};
        return image;
    }

    int width() const noexcept { return screenW; }
    int height() const noexcept { return screenH; }
    int count() const noexcept { return static_cast<int>(frames.size()); }
    int repeatCount() const noexcept { return repeats; }
    std::uint32_t duration() const noexcept { return totalMs; }
    void setBackground(Color c) noexcept { background.store(c, std::memory_order_relaxed); }
    // One playback canvas per handle. Lock before pinning the destination in JNI.
    std::mutex drawMutex;

    int decode(int number, Byte* out, std::size_t capacity) const noexcept {
        if (number < 0 || number >= count() || !out) return 0;
        const Frame& f = frames[number];
        std::size_t n = indexCount(f);
        if (capacity < n) return 0;
        auto used = decodeIndices(bytes.data() + f.dataBegin, bytes.data() + f.dataEnd, out, n);
        if (used < n && f.control.transparent >= 0)
            std::memset(out + used, f.control.transparent, n - used);
        // The JNI caller receives the delay, including when the stream ends early.
        return f.control.delay;
    }

    bool sampledSize(int sample, int& w, int& h) const noexcept {
        if (sample < 1 || (sample & (sample - 1)) != 0) return false;
        w = screenW / sample;
        h = screenH / sample;
        return w > 0 && h > 0;
    }

    bool draw(int number, const Byte* indices, std::size_t capacity,
              Surface dst, int sample) noexcept {
        int w, h;
        if (number < 0 || number >= count() || !indices || !sampledSize(sample, w, h) ||
            !dst.holds(w, h)) return false;
        const Frame& f = frames[number];
        const std::size_t limit = indexCount(f);
        const unsigned colorCount = f.localPalette.size ? f.localPalette.size
                                                        : static_cast<unsigned>(globalColors.size());
        if (capacity < limit || !colorCount) return false;

        if (!prepareCanvas(number, dst, sample)) return false;

        const Rect& r = f.rect;
        const int bottom = std::min(screenH, r.y + r.h);
        const int right = std::min(screenW, r.x + r.w);
        if (r.y >= bottom || r.x >= right) return true;
        std::array<Color, 256> localColors;
        const Color* colors = globalColors.data();
        if (f.localPalette.size) {
            expandPalette(f.localPalette, localColors.data());
            colors = localColors.data();
        }

        // Decode left the rows in file order. The native loop also caps *encoded*
        // rows by the clipped height; that matters for interlaced, overhanging frames.
        std::size_t src = 0;
        int rowsLeft = bottom - r.y;
        const int mask = sample - 1;
        // Coordinates refer to complete sample cells on the logical screen.
        const int firstIndex = (r.x | mask) - r.x;
        const std::size_t leftBytes = std::size_t(r.x / sample) * sizeof(Color);
        const int transparent = f.control.transparent;
        const bool opaqueFull = sample == 1 && transparent < 0 && colorCount == 256;
        auto pass = [&](int start, int step) {
            for (int row = start; row < r.h && rowsLeft && src < limit; row += step) {
                int y = r.y + row;
                if (y < bottom && (y & mask) == mask) {
                    const int n = static_cast<int>(std::min<std::size_t>(right - r.x, limit - src));
                    Byte* out = dst.row(y / sample) + leftBytes;
                    const Byte* in = indices + src;
                    if (opaqueFull) {
                        // An 8-bit index always addresses a full 256-color table.
                        for (int x = 0; x < n; ++x, out += sizeof(Color))
                            std::memcpy(out, &colors[in[x]], sizeof(Color));
                    } else {
                        for (int x = firstIndex; x < n; x += sample, out += sizeof(Color)) {
                            const unsigned i = in[x];
                            if (int(i) != transparent && i < colorCount)
                                std::memcpy(out, &colors[i], sizeof(Color));
                        }
                    }
                }
                src += r.w;
                --rowsLeft;
            }
        };
        if (f.interlaced) {
            pass(0, 8);
            pass(4, 8);
            pass(2, 4);
            pass(1, 2);
        } else {
            pass(0, 1);
        }
        return true;
    }

private:
    Image(std::vector<Byte> file, bool bitmapOrder)
        : bytes(std::move(file)), bitmapOrder(bitmapOrder),
          screenW(static_cast<int>(le16(bytes.data() + 6))),
          screenH(static_cast<int>(le16(bytes.data() + 8))) {}

    std::size_t indexCount(const Frame& f) const noexcept {
        return std::min(std::size_t(f.rect.w) * f.rect.h, std::size_t(screenW) * screenH);
    }
    Rect sampledRect(const Rect& r, int sample) const noexcept {
        const int left = std::min(screenW, r.x) / sample;
        const int top = std::min(screenH, r.y) / sample;
        return {left, top, std::min(screenW, r.x + r.w) / sample - left,
                std::min(screenH, r.y + r.h) / sample - top};
    }
    void clear(Surface dst, const Rect& r) const noexcept {
        const Color bg = background.load(std::memory_order_relaxed);
        for (int y = r.y; y < r.y + r.h; ++y) {
            Byte* row = dst.row(y);
            for (int x = r.x; x < r.x + r.w; ++x)
                std::memcpy(row + std::size_t(x) * sizeof(Color), &bg, sizeof(Color));
        }
    }
    bool prepareCanvas(int number, Surface dst, int sample) noexcept {
        const Rect next = frames[number].control.disposal == 3
                ? sampledRect(frames[number].rect, sample) : Rect{};
        const std::size_t pixels = std::size_t(next.w) * next.h;
        try {
            // Reserve before changing the caller's canvas or discarding a prior snapshot.
            savedPixels.reserve(pixels);
        } catch (const std::bad_alloc&) {
            return false;
        }

        if (number == 0) {
            clear(dst, {0, 0, screenW / sample, screenH / sample});
        } else {
            const Frame& previous = frames[number - 1];
            if (previous.control.disposal == 2) {
                clear(dst, sampledRect(previous.rect, sample));
            } else if (previous.control.disposal == 3 && lastFrame == number - 1 && lastSample == sample) {
                for (int row = 0; row < savedRect.h && savedRect.w; ++row) {
                    std::memcpy(dst.row(savedRect.y + row) + std::size_t(savedRect.x) * sizeof(Color),
                                savedPixels.data() + std::size_t(row) * savedRect.w,
                                std::size_t(savedRect.w) * sizeof(Color));
                }
            }
        }

        if (number == 0 || lastFrame != number || lastSample != sample) {
            savedPixels.resize(pixels);
            for (int row = 0; row < next.h && next.w; ++row) {
                std::memcpy(savedPixels.data() + std::size_t(row) * next.w,
                            dst.row(next.y + row) + std::size_t(next.x) * sizeof(Color),
                            std::size_t(next.w) * sizeof(Color));
            }
            savedRect = next;
        }
        lastFrame = number;
        lastSample = sample;
        return true;
    }
    static bool readPalette(Cursor& cur, Byte flags, Palette& table) noexcept {
        if (!(flags & 0x80)) return true;
        table = {cur.fileOffset(), 2u << (flags & 7)};
        return cur.take(3u * table.size) != nullptr;
    }
    void expandPalette(Palette p, Color* out) const noexcept {
        const Byte* rgb = bytes.data() + p.offset;
        for (unsigned i = 0; i < p.size; ++i, rgb += 3) {
            Color red = rgb[0], green = rgb[1], blue = rgb[2];
            out[i] = 0xff000000u | (green << 8) |
                     (bitmapOrder ? ((blue << 16) | red) : ((red << 16) | blue));
        }
    }
    bool extension(Cursor& cur, Control& ctl) noexcept {
        int label = cur.byte();
        if (label == 0xf9) {
            const Byte* gce = cur.take(6); // size, packed, delay LE, transparent index, terminator
            if (!gce || gce[0] != 4 || gce[5] != 0) return false;
            int cs = static_cast<int>(le16(gce + 2));
            ctl.delay = cs <= 1 ? 100 : cs * 10;
            ctl.disposal = (gce[1] >> 2) & 7;
            ctl.transparent = (gce[1] & 1) ? gce[4] : -1;
            return true;
        }
        if (label == 0xff) {
            if (cur.byte() != 11) return false;
            const Byte* app = cur.take(11);
            if (!app) return false;
            const bool loop = !std::memcmp(app, "NETSCAPE2.0", 11) ||
                              !std::memcmp(app, "ANIMEXTS1.0", 11);
            return cur.skipBlocks(loop ? &repeats : nullptr);
        }
        if (label == 0x01 && (cur.byte() != 12 || !cur.take(12))) return false;
        return (label == 0x01 || label == 0xfe) && cur.skipBlocks();
    }
    bool index() {
        Cursor cur(bytes, 13);
        Palette global;
        if (!readPalette(cur, bytes[10], global)) return false;
        globalColors.resize(global.size);
        expandPalette(global, globalColors.data());
        if (bytes[11] < global.size) setBackground(globalColors[bytes[11]]);
        Control control;
        for (;;) {
            int tag = cur.byte();
            if (tag == 0x3b) continue; // the native indexer advances one byte on the trailer
            if (tag == 0x21) {
                if (!extension(cur, control)) break;
                continue;
            }
            if (tag != 0x2c) break;
            const Byte* desc = cur.take(9);
            if (!desc) break;
            Frame f;
            f.rect = {int(le16(desc)), int(le16(desc + 2)), int(le16(desc + 4)), int(le16(desc + 6))};
            if (!f.rect.w || !f.rect.h) break;
            f.interlaced = (desc[8] & 0x40) != 0;
            if (!readPalette(cur, desc[8], f.localPalette)) break;
            f.dataBegin = cur.fileOffset(); // includes the minimum code size
            if (cur.byte() < 0 || !cur.skipBlocks()) break;
            f.dataEnd = cur.fileOffset();   // just past this frame's terminator
            f.control = control;
            if (frames.size() == maxFrames) return false;
            frames.push_back(f);
            totalMs += static_cast<std::uint32_t>(control.delay);
            control = {};
        }
        return !frames.empty();
    }

    const std::vector<Byte> bytes;
    const bool bitmapOrder;
    const int screenW, screenH;
    std::vector<Color> globalColors; // expanded once, immutable after open
    std::vector<Frame> frames;
    std::uint32_t totalMs = 0;
    int repeats = 0; // Extra passes after the initial one; -1 is infinite.
    std::atomic<Color> background{0};
    int lastFrame = -1;
    int lastSample = 0;
    Rect savedRect;
    std::vector<Color> savedPixels;
};

} // namespace qpic::gif
