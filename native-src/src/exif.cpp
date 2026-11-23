// JPEG/EXIF JNI in libqpicjni156. Address references are to ghidra-*-final
// (image base 0x10000). The file descriptor, parsed tag views, and the JPEG
// APP1 on disk have distinct lifetimes; in particular SaveTo is not a re-open.
#include "qpic_jni.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <memory>
#include <mutex>
#include <new>
#include <utility>
#include <vector>

#include <sys/types.h>
#include <unistd.h>

namespace {

using Byte = std::uint8_t;
using Bytes = std::vector<Byte>;
constexpr std::size_t kExifIdSize = 6;
constexpr std::size_t kEntrySize = 12;
constexpr std::size_t kMaxPayload = 65535 - 2; // JPEG segment length includes itself
constexpr std::uint16_t kModel = 0x0110, kOrientation = 0x0112;
constexpr std::uint16_t kThumbOffset = 0x0201, kThumbLength = 0x0202;
constexpr std::uint16_t kExifIFD = 0x8769, kGpsIFD = 0x8825;
enum Directory { Root, Preview, Exif, Gps };
enum Format : std::uint16_t {
    UByte = 1, Ascii, UShort, ULong, Rational, SByte, Undefined, SShort,
    SLong, SRational, Float, Double
};
constexpr Byte kWidths[] = {0, 1, 1, 2, 4, 8, 1, 1, 2, 4, 8, 4, 8};

struct ByteOrder {
    bool big = false;

    std::uint16_t u16(const Byte* p) const {
        return big ? (p[0] << 8) | p[1] : (p[1] << 8) | p[0];
    }
    std::uint32_t u32(const Byte* p) const {
        const std::uint32_t a = u16(p), b = u16(p + 2);
        return big ? (a << 16) | b : (b << 16) | a;
    }
    void put16(Byte* p, std::uint16_t v) const {
        p[big ? 0 : 1] = static_cast<Byte>(v >> 8);
        p[big ? 1 : 0] = static_cast<Byte>(v);
    }
    void put32(Byte* p, std::uint32_t v) const {
        put16(p + (big ? 0 : 2), static_cast<std::uint16_t>(v >> 16));
        put16(p + (big ? 2 : 0), static_cast<std::uint16_t>(v));
    }
};
constexpr ByteOrder kNetworkOrder{true};

std::int32_t signed32(std::uint32_t v) {
    return v <= 0x7fffffffU ? static_cast<std::int32_t>(v) : -1 - static_cast<std::int32_t>(~v);
}

struct Tag {
    std::uint16_t id = 0;
    std::uint16_t type = 0;
    std::uint32_t count = 0;
    std::uint32_t size = 0;
    std::uint32_t offset = 0;       // TIFF-relative for out-of-line data
    std::array<Byte, 4> literal{}; // includes the original inline padding

    const Byte* data(const Bytes& tiff) const {
        return size > 4 ? tiff.data() + offset : literal.data();
    }
};

void entryHeader(Byte* dest, ByteOrder order, std::uint16_t id,
                 std::uint16_t type, std::uint32_t count) {
    order.put16(dest, id);
    order.put16(dest + 2, type);
    order.put32(dest + 4, count);
}

void longEntry(Byte* dest, ByteOrder order, std::uint16_t id, std::uint32_t value) {
    entryHeader(dest, order, id, ULong, 1);
    order.put32(dest + 8, value);
}

class Metadata {
public:
    ByteOrder order;
    jint orientation = 0;
    std::uint32_t orientationEntry = 0; // original IFD0 record, not its value field
    std::size_t payloadSize = 0;        // includes "Exif\0\0", not the marker/length

    bool parse(Bytes tiff) {
        if (tiff.size() < 8) return false;
        if (tiff[0] == 'M' && tiff[1] == 'M') order.big = true;
        else if (tiff[0] == 'I' && tiff[1] == 'I') order.big = false;
        else return false;
        if (order.u16(tiff.data() + 2) != 42) return false;

        original_ = std::move(tiff);
        // Far more than the number of distinct 12-byte records that fit in
        // one APP1. Bound aggregate work for repeated references as well as depth.
        std::size_t visitsLeft = original_.size();
        if (!parseDirectory(order.u32(original_.data() + 4), Root, 0, visitsLeft)) return false;
        payloadSize = kExifIdSize + original_.size();
        const std::size_t available = thumbOffset_ && thumbOffset_ < original_.size()
                                    ? original_.size() - thumbOffset_ : 0;
        thumbLength_ = std::min<std::size_t>(thumbLength_, available);
        return true;
    }

    const Tag* inDirectory(Directory dir, jint id) const {
        for (const Tag& tag : dirs_[dir]) {
            if (tag.id == id) return &tag;
        }
        return nullptr;
    }

    const Tag* find(jint id, bool gps) const {
        if (const Tag* t = inDirectory(gps ? Gps : Root, id)) return t;
        if (!gps) {
            if (const Tag* t = inDirectory(Exif, id)) return t;
        }
        // Even a GPS lookup has this high-tag fallback (ARM 0x12d50).
        return id > 0x7fff ? inDirectory(Preview, id) : nullptr;
    }

    const Byte* data(const Tag& t) const { return t.data(original_); }
    std::size_t thumbnailSize() const { return thumbLength_; }
    const Byte* thumbnail() const {
        return thumbLength_ ? original_.data() + thumbOffset_ : nullptr;
    }
    void dropThumbnail() { thumbLength_ = 0; thumbOffset_ = 0; }

    jint integer(const Tag& t) const {
        const Byte* p = data(t);
        switch (t.type) {
            case UByte: return p[0];
            // ARM used ldrb; x86 used movsx. Both are plain char on their ABI.
            case SByte: return *reinterpret_cast<const char*>(p);
            case UShort: return order.u16(p);
            case SShort: {
                const int v = order.u16(p);
                return v < 0x8000 ? v : v - 0x10000;
            }
            case ULong:
            case SLong: return signed32(order.u32(p));
            default: return 0;
        }
    }

    double real(const Tag& t, std::size_t indexBytes) const {
        if (indexBytes >= t.size) return 0.0;
        const Byte* p = data(t) + indexBytes;
        const std::size_t remaining = t.size - indexBytes;
        if ((t.type == Rational || t.type == SRational) && remaining >= 8) {
            // Both TIFF rational types go through Get32S on both ABIs.
            const std::int32_t divisor = signed32(order.u32(p + 4));
            return divisor ? static_cast<double>(signed32(order.u32(p))) / divisor : 0.0;
        }
        // These two formats are native little-endian loads even in MM TIFFs.
        // memcpy also handles unaligned values in the packed directory layout.
        if (t.type == Float && remaining >= sizeof(float)) {
            float value;
            std::memcpy(&value, p, sizeof(value));
            return value;
        }
        if (t.type == Double && remaining >= sizeof(double)) {
            double value;
            std::memcpy(&value, p, sizeof(value));
            return value;
        }
        return 0.0;
    }

    // ARM 0x12f08/0x12df4 and x86 0x12ad0. Layout is deliberately packed:
    // IFD0 entries, its values, then EXIF and GPS tables with their values.
    // Sub-IFDs have no reserved next-pointer. Ordinary IFD1 tags are not emitted.
    bool rebuild(Bytes& out) {
        const Tag direction = orientationTag();
        const auto& root = dirs_[Root];
        std::size_t rootCount = root.size() + 1;
        std::uint64_t extra = externalSize(root);
        for (Directory dir : {Exif, Gps}) {
            const auto& tags = dirs_[dir];
            if (!tags.empty()) {
                ++rootCount;
                extra += 2 + kEntrySize * std::uint64_t(tags.size()) + externalSize(tags);
            }
        }
        // 6-byte Exif ID + 8-byte TIFF header + count + next-IFD pointer.
        const std::uint64_t core = 20 + kEntrySize * std::uint64_t(rootCount) + extra;
        if (core > kMaxPayload) return false;
        const bool keepThumb = thumbLength_ != 0 && core + 30 + thumbLength_ <= payloadSize;
        const std::size_t wireSize = std::max(payloadSize, static_cast<std::size_t>(core));

        // The thumbnail layout reserves 30 bytes before the value area, then
        // emits a separate 26-byte IFD1 just before the JPEG bytes. Stage the
        // whole layout; the legacy marker declares only wireSize bytes.
        const std::size_t layoutSize = keepThumb
            ? std::max(wireSize, static_cast<std::size_t>(core) + 30 + 26 + thumbLength_)
            : wireSize;
        out.assign(layoutSize, 0);
        std::memcpy(out.data(), "Exif\0", kExifIdSize);
        Byte* base = out.data() + kExifIdSize;
        base[0] = base[1] = order.big ? 'M' : 'I';
        order.put16(base + 2, 42);
        order.put32(base + 4, 8);
        order.put16(base + 8, static_cast<std::uint16_t>(rootCount));
        std::size_t entry = 10;
        std::size_t values = 14 + kEntrySize * rootCount + (keepThumb ? 30 : 0);
        auto emit = [&](const Tag& tag, std::size_t& record) {
            entryHeader(base + record, order, tag.id, tag.type, tag.count);
            if (tag.size <= 4) {
                std::memcpy(base + record + 8, tag.literal.data(), 4);
            } else {
                order.put32(base + record + 8, static_cast<std::uint32_t>(values));
                std::memcpy(base + values, data(tag), tag.size);
                values += tag.size;
            }
            record += kEntrySize;
        };
        for (const Tag& tag : root) emit(tag, entry);
        emit(direction, entry);
        for (Directory dir : {Exif, Gps}) {
            const auto& tags = dirs_[dir];
            if (tags.empty()) continue;
            longEntry(base + entry, order, dir == Exif ? kExifIFD : kGpsIFD,
                      static_cast<std::uint32_t>(values));
            entry += kEntrySize;
            order.put16(base + values, static_cast<std::uint16_t>(tags.size()));
            std::size_t childEntry = values + 2;
            values = childEntry + kEntrySize * tags.size();
            for (const Tag& tag : tags) emit(tag, childEntry);
        }
        if (keepThumb) {
            order.put32(base + entry, static_cast<std::uint32_t>(values));
            order.put16(base + values, 2);
            longEntry(base + values + 2, order, kThumbOffset, static_cast<std::uint32_t>(values + 26));
            longEntry(base + values + 14, order, kThumbLength, static_cast<std::uint32_t>(thumbLength_));
            std::memcpy(base + values + 26, thumbnail(), thumbLength_);
        } else {
            dropThumbnail();
        }
        // Only a parsed IFD0 persists. With an EXIF-less source the original
        // built a temporary directory. With a parsed IFD0, repeated rebuilds
        // append orientation records and FindTag continues to return the first.
        if (!original_.empty()) dirs_[Root].push_back(direction);
        out.resize(wireSize);
        payloadSize = wireSize;
        return true;
    }

    std::array<Byte, kEntrySize> orientationRecord() const {
        std::array<Byte, kEntrySize> result{};
        entryHeader(result.data(), order, kOrientation, UShort, 1);
        order.put16(result.data() + 8, static_cast<std::uint16_t>(orientation));
        return result;
    }

private:
    // All parsed tag data (including IFD1-only tags) stays owned until close.
    // Repacking changes locations, not the bytes returned by a tag lookup.
    Bytes original_; // starts at II/MM
    std::array<std::vector<Tag>, 4> dirs_;
    std::uint32_t thumbOffset_ = 0;
    std::size_t thumbLength_ = 0;

    Tag orientationTag() const {
        Tag t;
        t.id = kOrientation;
        t.type = UShort;
        t.count = 1;
        t.size = 2;
        order.put16(t.literal.data(), static_cast<std::uint16_t>(orientation));
        return t;
    }

    static std::uint64_t externalSize(const std::vector<Tag>& tags) {
        std::uint64_t size = 0;
        for (const Tag& tag : tags) if (tag.size > 4) size += tag.size;
        return size;
    }

    bool parseTag(const Byte* entry, Tag& tag) const {
        tag.id = order.u16(entry);
        tag.type = order.u16(entry + 2);
        if (tag.type < UByte || tag.type > Double) return false;
        tag.count = order.u32(entry + 4);
        const std::uint64_t size = std::uint64_t(tag.count) * kWidths[tag.type];
        if (size > original_.size()) return false;
        tag.size = static_cast<std::uint32_t>(size);
        if (size <= 4) {
            std::memcpy(tag.literal.data(), entry + 8, 4);
            return true;
        }
        tag.offset = order.u32(entry + 8);
        return tag.offset != 0 && tag.offset <= original_.size() - size;
    }

    // ParseIFD (ARM 0x13244, x86 0x11780). Special tags are consumed, not
    // exposed as ordinary entries. GPS is the exception: its tag space is local.
    bool parseDirectory(std::uint32_t start, Directory dir, unsigned depth, std::size_t& visitsLeft) {
        const std::size_t end = original_.size();
        if (depth >= 4 || start < 8 || start >= end || end - start <= 2 || !visitsLeft) return false;
        const Byte* base = original_.data();
        const unsigned count = order.u16(base + start);
        const std::size_t first = start + 2;
        const std::size_t after = first + kEntrySize * count;
        if (after > end) return false;
        const std::size_t tail = end - after;
        if (tail == 1 || tail == 3) return false;
        auto outsideTable = [=](std::uint32_t p) { return p < start || p >= after + 4; };
        for (std::size_t pos = first; pos < after && visitsLeft; pos += kEntrySize) {
            --visitsLeft;
            Tag tag;
            if (!parseTag(base + pos, tag)) break; // keep successfully read prefix
            if (dir != Gps) {
                switch (tag.id) {
                    case kOrientation:
                        if (dir == Root && !orientationEntry) {
                            orientationEntry = static_cast<std::uint32_t>(pos);
                            orientation = integer(tag);
                        }
                        continue;
                    case kThumbOffset: thumbOffset_ = static_cast<std::uint32_t>(integer(tag)); continue;
                    case kThumbLength: thumbLength_ = static_cast<std::uint32_t>(integer(tag)); continue;
                    case kExifIFD:
                    case kGpsIFD: {
                        const auto child = order.u32(data(tag));
                        if (outsideTable(child))
                            parseDirectory(child, tag.id == kExifIFD ? Exif : Gps, depth + 1, visitsLeft);
                        continue;
                    }
                    case 0x0111: // StripOffsets
                    case 0x0117: // StripByteCounts
                    case 0xa005: // InteroperabilityIFDPointer
                        continue;
                }
            }
            dirs_[dir].push_back(tag);
        }
        if (dir == Root && tail > 4) {
            const auto next = order.u32(base + after);
            if (next && outsideTable(next)) parseDirectory(next, Preview, depth + 1, visitsLeft);
        }
        return true;
    }
};

bool readBlock(int fd, void* buffer, std::size_t size) {
    return ::read(fd, buffer, size) == static_cast<ssize_t>(size);
}
bool writeBlock(int fd, const void* buffer, std::size_t size) {
    return ::write(fd, buffer, size) == static_cast<ssize_t>(size);
}
bool addOffset(off_t from, std::size_t count, off_t& to) {
    if (from < 0 || count > static_cast<std::uintmax_t>(std::numeric_limits<off_t>::max() - from))
        return false;
    to = from + static_cast<off_t>(count);
    return true;
}
bool seekTo(int fd, off_t pos) { return ::lseek(fd, pos, SEEK_SET) == pos; }

struct SaveOffset {
    const int fd;
    const off_t position;
    explicit SaveOffset(int fd) : fd(fd), position(::lseek(fd, 0, SEEK_CUR)) {}
    ~SaveOffset() { if (position != -1) seekTo(fd, position); }
};

struct Segment {
    Byte code;
    std::size_t size;
    off_t payload;
};

bool nextSegment(int fd, off_t start, Segment& seg) {
    Byte previous = 0;
    for (unsigned i = 0; i < 16; ++i) {
        Byte b;
        if (!readBlock(fd, &b, 1)) return false;
        if (previous == 0xff && b != 0xff) {
            Byte length[2];
            if (!readBlock(fd, length, 2) || kNetworkOrder.u16(length) < 2) return false;
            seg.code = b;
            seg.size = kNetworkOrder.u16(length) - 2;
            return addOffset(start, i + 3, seg.payload);
        }
        previous = b;
    }
    return false;
}

bool frameHeader(Byte code) {
    return code >= 0xc0 && code <= 0xcf && code != 0xc4 && code != 0xc8 && code != 0xcc;
}

bool panoramaNamespace(const Byte* data, std::size_t size) {
    constexpr char ns[] = "http://ns.google.com/photos/1.0/panorama/";
    std::size_t matched = 0;
    for (std::size_t i = 0; i < size; ++i) {
        if (data[i] == ns[matched]) {
            if (++matched == sizeof(ns) - 1) return true;
        } else {
            matched = 0;
        }
    }
    return false;
}

bool s3MiniEndMarker(int fd) {
    // CheckS3MiniPhotoEOI (ARM 0x12c34), not a scan of the JPEG entropy stream.
    for (off_t delta = -3354; delta > -3364; delta -= 2) {
        Byte pair[2];
        if (::lseek(fd, delta, SEEK_END) <= 0 || !readBlock(fd, pair, 2)) return false;
        if (pair[0] == 0xff && pair[1] == 0xd9) {
            Byte before;
            return ::lseek(fd, -3, SEEK_CUR) > 0 && readBlock(fd, &before, 1) && before != 0xff;
        }
        if (pair[0] || pair[1]) return false;
    }
    return false;
}

bool growFile(int fd, off_t at, std::size_t amount) {
    off_t end = ::lseek(fd, 0, SEEK_END);
    off_t newEnd;
    if (end < at || !addOffset(end, amount, newEnd)) return false;
    // Move backwards so an overlapping source and destination are safe even
    // when an insertion is smaller than a chunk (ARM 0x13860, x86 0x13750).
    std::array<Byte, 4096> chunk;
    while (end > at) {
        const auto n = static_cast<std::size_t>(std::min<off_t>(end - at, chunk.size()));
        end -= static_cast<off_t>(n);
        newEnd -= static_cast<off_t>(n);
        if (!seekTo(fd, end) || !readBlock(fd, chunk.data(), n) ||
            !seekTo(fd, newEnd) || !writeBlock(fd, chunk.data(), n))
            return false;
    }
    return seekTo(fd, at);
}

bool saveExif(int fd, off_t oldPayloadPos, std::size_t oldSize, const Bytes& payload) {
    if (fd < 0 || payload.empty() || payload.size() > kMaxPayload) return false;
    // No recognized APP1: insert immediately after the SOI (absolute offset 2).
    const off_t at = oldPayloadPos > 4 ? oldPayloadPos - 4 : 2;
    if (payload.size() > oldSize) {
        const std::size_t growth = payload.size() - oldSize + (oldSize ? 0 : 4);
        if (!growFile(fd, at, growth)) return false;
    } else if (!seekTo(fd, at)) {
        return false;
    }
    // A shorter source doesn't shrink a destination's file or clear its tail.
    Byte header[] = {0xff, 0xe1, 0, 0};
    kNetworkOrder.put16(header + 2, static_cast<std::uint16_t>(payload.size() + 2));
    return writeBlock(fd, header, sizeof(header)) && writeBlock(fd, payload.data(), payload.size());
}

class Jpeg {
public:
    std::mutex mutex;
    Metadata meta;
    ~Jpeg() { if (fd_ >= 0) ::close(fd_); }

    bool open(int fd) {
        SaveOffset saved(fd);
        Byte soi[2];
        if (!readBlock(fd, soi, sizeof(soi)) || soi[0] != 0xff || soi[1] != 0xd8) return false;
        off_t cursor;
        if (!addOffset(saved.position < 0 ? 0 : saved.position, 2, cursor)) return false;
        bool gotFrame = false;
        for (unsigned i = 0; i < 65; ++i) {
            Segment s;
            if (!nextSegment(fd, cursor, s)) { meta.orientation = 0; break; }
            if (s.code == 0xda) break; // SOS
            if (frameHeader(s.code)) {
                Byte sof[8];
                if (s.size < sizeof(sof) || !readBlock(fd, sof, sizeof(sof))) {
                    meta.orientation = 0;
                    break;
                }
                height_ = kNetworkOrder.u16(sof + 1);
                width_ = kNetworkOrder.u16(sof + 3);
                components_ = sof[5];
                samplingOK_ = components_ > 1 || sof[7] == 0x11;
                gotFrame = true;
            } else if (s.code == 0xe1) {
                readApp1(fd, s);
            }
            if (!addOffset(s.payload, s.size, cursor) || !seekTo(fd, cursor)) {
                meta.orientation = 0;
                break;
            }
        }
        if (!gotFrame) return false;
        const Tag* model = meta.inDirectory(Root, kModel);
        if (model && model->size >= 8 && std::memcmp(meta.data(*model), "GT-I8190", 8) == 0) {
            if (!s3MiniEndMarker(fd)) samplingOK_ = false;
        }
        fd_ = ::dup(fd);
        return true;
    }

    jint info(jint selector) const {
        switch (selector) {
            case 1: return width_;
            case 2: return height_;
            case 3: return components_;
            case 4:
                switch (meta.orientation) {
                    case 3: return 180;
                    case 6: return 90;
                    case 8: return 270;
                    default: return 0;
                }
            case 10: return panorama_;
            case 11: return samplingOK_;
            default: return 0;
        }
    }

    bool setDegrees(jint degrees) {
        if (fd_ < 0) return false;
        // Original 32-bit add followed by signed remainder (not floor-mod).
        switch (signed32(static_cast<std::uint32_t>(degrees) + 360U) % 360) {
            case 90: meta.orientation = 6; break;
            case 180: meta.orientation = 3; break;
            case 270: meta.orientation = 8; break;
            default: meta.orientation = 1; break;
        }
        if (meta.orientationEntry) {
            off_t entry;
            const auto record = meta.orientationRecord();
            return addOffset(app1Pos_, kExifIdSize + meta.orientationEntry, entry) && seekTo(fd_, entry)
                && writeBlock(fd_, record.data(), record.size());
        }
        const std::size_t previous = meta.payloadSize;
        Bytes payload;
        return meta.rebuild(payload) && saveExif(fd_, app1Pos_, previous, payload);
    }

    bool saveTo(Jpeg& target) {
        meta.orientation = 1;
        meta.dropThumbnail();
        Bytes payload;
        if (!meta.rebuild(payload)) return false;
        return saveExif(target.fd_, target.app1Pos_, target.meta.payloadSize, payload);
    }

private:
    int fd_ = -1;
    off_t app1Pos_ = 0;
    jint width_ = 0, height_ = 0, components_ = 0;
    bool samplingOK_ = false, panorama_ = false;

    void readApp1(int fd, const Segment& s) {
        if (s.size < 14) return;
        Byte header[32];
        const std::size_t head = std::min(s.size, sizeof(header));
        if (!readBlock(fd, header, head)) return;
        constexpr char xmpId[] = "http://ns.adobe.com/xap/1.0/";
        // The bounded string comparison stops at the first NUL in the Exif ID.
        const bool exif = !app1Pos_ && std::memcmp(header, "Exif", sizeof("Exif")) == 0;
        const bool xmp = !panorama_ && head >= sizeof(xmpId) &&
                         std::memcmp(header, xmpId, sizeof(xmpId)) == 0;
        if (!exif && !xmp) return;
        const std::size_t prefix = exif ? kExifIdSize : sizeof(xmpId);
        Bytes body(s.size - prefix);
        if (head > prefix) std::memcpy(body.data(), header + prefix, head - prefix);
        if (head < s.size && !readBlock(fd, body.data() + (head - prefix), s.size - head)) return;
        if (exif) {
            Metadata parsed;
            if (parsed.parse(std::move(body))) {
                meta = std::move(parsed);
                app1Pos_ = s.payload;
            }
        } else {
            panorama_ = panoramaNamespace(body.data(), body.size());
        }
    }
};

qpic::Handles<Jpeg> images;

jbyteArray byteArray(JNIEnv* env, const Byte* data, std::size_t size) {
    if (!data || !size) return nullptr;
    const jsize count = static_cast<jsize>(size); // all data comes from a single APP1
    jbyteArray result = env->NewByteArray(count);
    if (result) env->SetByteArrayRegion(result, 0, count, reinterpret_cast<const jbyte*>(data));
    return result;
}

// The shared JNI handle table and these containers use libc++ exceptions.
template<class Result, class F>
Result allocating(Result fallback, F&& f) {
    try { return f(); } catch (const std::bad_alloc&) { return fallback; }
}

} // namespace

extern "C" JNIEXPORT jint JNICALL QPIC(exifOpenFD)(JNIEnv*, jclass, jint fd, jboolean) {
    if (fd < 0) return 0;
    return allocating(jint(0), [&]() -> jint {
        auto image = std::make_shared<Jpeg>();
        return image->open(fd) ? images.add(std::move(image)) : 0;
    });
}

extern "C" JNIEXPORT void JNICALL QPIC(exifClose)(JNIEnv*, jclass, jint handle) {
    images.erase(handle);
}

extern "C" JNIEXPORT jint JNICALL QPIC(exifGetInfo)(JNIEnv*, jclass, jint handle, jint selector) {
    auto image = images.get(handle);
    if (!image) return 0;
    std::lock_guard<std::mutex> lock(image->mutex);
    return image->info(selector);
}

extern "C" JNIEXPORT jbyteArray JNICALL QPIC(exifGetThumbnail)(JNIEnv* env, jclass, jint handle) {
    auto image = images.get(handle);
    if (!image) return nullptr;
    std::lock_guard<std::mutex> lock(image->mutex);
    return byteArray(env, image->meta.thumbnail(), image->meta.thumbnailSize());
}

extern "C" JNIEXPORT jobject JNICALL QPIC(exifGetValue)(JNIEnv* env, jclass, jint handle,
                                                       jint id, jboolean gps) {
    auto image = images.get(handle);
    if (!image) return nullptr;
    std::lock_guard<std::mutex> lock(image->mutex);
    const Metadata& meta = image->meta;
    const Tag* t = meta.find(id, gps != 0);
    if (!t) return nullptr;
    switch (t->type) {
        case UByte: case SByte: case UShort: case SShort: case ULong: case SLong:
            return qpic::boxInt(env, meta.integer(*t));
        case Rational: case SRational: case Float: case Double:
            return qpic::boxDouble(env, meta.real(*t, 0));
        case Ascii: {
            const Byte* p = meta.data(*t);
            const auto* nul = static_cast<const Byte*>(std::memchr(p, 0, t->size));
            return byteArray(env, p, nul ? static_cast<std::size_t>(nul - p) : t->size);
        }
        default: return nullptr;
    }
}

extern "C" JNIEXPORT jdoubleArray JNICALL QPIC(exifGet3RealValue)(JNIEnv* env, jclass,
                                                                 jint handle, jint id, jboolean gps) {
    auto image = images.get(handle);
    if (!image) return nullptr;
    std::lock_guard<std::mutex> lock(image->mutex);
    const Metadata& meta = image->meta;
    const Tag* t = meta.find(id, gps != 0);
    if (!t || t->size < 24) return nullptr;
    const jdouble v[] = {meta.real(*t, 0), meta.real(*t, 8), meta.real(*t, 16)};
    jdoubleArray result = env->NewDoubleArray(3);
    if (result) env->SetDoubleArrayRegion(result, 0, 3, v);
    return result;
}

extern "C" JNIEXPORT jboolean JNICALL QPIC(exifSetDegrees)(JNIEnv*, jclass, jint handle, jint degrees) {
    auto image = images.get(handle);
    if (!image) return JNI_FALSE;
    std::lock_guard<std::mutex> lock(image->mutex);
    return allocating(false, [&] { return image->setDegrees(degrees); }) ? JNI_TRUE : JNI_FALSE;
}

extern "C" JNIEXPORT jboolean JNICALL QPIC(exifSaveTo)(JNIEnv*, jclass, jint source, jint target) {
    auto from = images.get(source), to = images.get(target);
    if (!from || !to) return JNI_FALSE;
    auto save = [&] { return from->saveTo(*to); };
    if (from == to) {
        std::lock_guard<std::mutex> lock(from->mutex);
        return allocating(false, save) ? JNI_TRUE : JNI_FALSE;
    }
    std::unique_lock<std::mutex> a(from->mutex, std::defer_lock), b(to->mutex, std::defer_lock);
    std::lock(a, b);
    return allocating(false, save) ? JNI_TRUE : JNI_FALSE;
}
