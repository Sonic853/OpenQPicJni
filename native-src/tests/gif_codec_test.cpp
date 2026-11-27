// c++ -std=c++17 -O2 tests/gif_codec_test.cpp -o gif_codec_test
#include "../src/gif_codec.hpp"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <initializer_list>
#include <iterator>

namespace {
using namespace qpic::gif;
using Bytes = std::vector<Byte>;
using Code = std::pair<unsigned, unsigned>; // value and independently specified width

void check(bool ok, const char* message) {
    if (!ok) {
        std::fprintf(stderr, "GIF test failed: %s\n", message);
        std::exit(1);
    }
}
void add(Bytes& a, const Bytes& b) { a.insert(a.end(), b.begin(), b.end()); }
void u16(Bytes& a, int n) { add(a, {Byte(n), Byte(n >> 8)}); }

Bytes codes(unsigned minimum, const std::vector<Code>& sequence, std::size_t blockSize) {
    Bytes raw, data{Byte(minimum)};
    unsigned bits = 0, pending = 0;
    for (auto [v, width] : sequence) {
        check(v < (1u << width), "fixture code fits");
        pending |= v << bits;
        bits += width;
        while (bits >= 8) {
            raw.push_back(Byte(pending));
            pending >>= 8;
            bits -= 8;
        }
    }
    if (bits) raw.push_back(Byte(pending));
    for (std::size_t start = 0; start < raw.size(); start += blockSize) {
        auto n = std::min(blockSize, raw.size() - start);
        data.push_back(Byte(n));
        data.insert(data.end(), raw.begin() + start, raw.begin() + start + n);
    }
    data.push_back(0);
    return data;
}

Bytes literals(const Bytes& indices, unsigned minBits = 2) {
    std::vector<Code> stream;
    for (Byte index : indices) {
        stream.emplace_back(1u << minBits, minBits + 1);
        stream.emplace_back(index, minBits + 1);
    }
    stream.emplace_back((1u << minBits) + 1, minBits + 1);
    return codes(minBits, stream, 3);
}

Byte tableFlag(const Bytes& rgb) {
    if (rgb.empty()) return 0;
    for (unsigned i = 0; i < 8; ++i)
        if (rgb.size() == 3u * (2u << i)) return Byte(0x80 | i);
    std::abort();
}

Bytes header(int w, int h, const Bytes& rgb, Byte bg) {
    Bytes data{'G', 'I', 'F', '8', '9', 'a'};
    u16(data, w);
    u16(data, h);
    add(data, {tableFlag(rgb), bg, 0});
    add(data, rgb);
    return data;
}
void gce(Bytes& data, int cs, int dispose, int transparent = -1) {
    add(data, {0x21, 0xf9, 4, Byte(dispose * 4 + (transparent != -1))});
    u16(data, cs);
    add(data, {Byte(transparent), 0});
}
void frame(Bytes& data, Rect r, const Bytes& payload, const Bytes& local = {}, bool interlace = false) {
    data.push_back(0x2c);
    for (int n : {r.x, r.y, r.w, r.h}) u16(data, n);
    data.push_back(Byte(tableFlag(local) | (interlace ? 0x40 : 0)));
    add(data, local);
    add(data, payload);
}

void dictionary() {
    auto kw = codes(2, {{4,3}, {0,3}, {1,3}, {6,3}, {8,4}, {5,4}}, 1);
    Bytes out(10, 99);
    auto n = decodeIndices(kw.data(), kw.data() + kw.size(), out.data(), out.size());
    check(n == 7 && out == Bytes({0,1,0,1,0,1,0,99,99,99}), "KwKwK across sub-blocks");

    std::vector<Code> sequence{{4,3}};
    Bytes expected;
    for (unsigned i = 0; i < 4500; ++i) {
        unsigned before = 6 + (i > 0 ? i - 1 : 0);
        unsigned width = 3;
        while (width < 12 && (1u << width) <= before) ++width;
        sequence.emplace_back(i & 3, width);
        expected.push_back(Byte(i & 3));
    }
    sequence.insert(sequence.end(), {{4,12}, {3,3}, {5,3}});
    expected.push_back(3);
    auto growth = codes(2, sequence, 17);
    out.assign(expected.size() + 1, 99);
    n = decodeIndices(growth.data(), growth.data() + growth.size(), out.data(), out.size());
    check(n == expected.size() && out.back() == 99 &&
          std::equal(expected.begin(), expected.end(), out.begin()), "12-bit ceiling, Clear and End");

    for (auto [minimum, literal] : {Code{1,1}, Code{11,0x345}}) {
        const unsigned clear = 1u << minimum;
        // With min=1, initial next code is already 4; width grows after the first literal.
        auto edge = codes(minimum, {{clear, minimum + 1}, {literal, minimum + 1},
                                    {clear + 1, minimum == 1 ? 3u : minimum + 1}}, 1);
        n = decodeIndices(edge.data(), edge.data() + edge.size(), out.data(), 2);
        check(n == 1 && out[0] == Byte(literal), "native minimum-code-size range");
    }
}

void animation(bool bitmap) {
    const Bytes global{0,0,0, 0xb4,2,3, 5,0xa6,7, 9,10,0xbb};
    const Bytes local{0,0,0, 0xfc,0xa0,0x10, 0x30,0x40,0x50, 6,7,8};
    Bytes file = header(4, 2, global, 3);
    add(file, {0x21,0xff,11,'N','E','T','S','C','A','P','E','2','.','0',3,1,5,0,0});
    gce(file, 1, 2, 0);
    add(file, {0x21,0xfe,2,'a','b',1,'c',0});
    add(file, {0x21,1,12, 0,0,0,0,4,0,2,0,1,1,1,0, 1,'T',0});
    frame(file, {0,0,2,1}, literals({1,0}));
    gce(file, 7, 3, 2);
    frame(file, {1,0,1,2}, literals({1,2}), local);
    gce(file, 2, 3);
    frame(file, {3,1,1,1}, literals({2}));
    frame(file, {2,0,1,1}, literals({0}));
    gce(file, 0, 3);
    frame(file, {0,1,1,1}, literals({1}));
    frame(file, {3,0,1,1}, literals({2}));
    file.push_back(0x3b);
    auto gif = Image::open(std::move(file), bitmap);
    check(gif && gif->width() == 4 && gif->height() == 2 && gif->count() == 6 &&
          gif->duration() == 490 && gif->repeatCount() == 5, "container index, duration and loop extension");

    const Color K = 0xff000000, C = 0x793412cd; // pass-through background even in Bitmap mode
    const Color R = bitmap ? 0xff0302b4 : 0xffb40203;
    const Color G = bitmap ? 0xff07a605 : 0xff05a607;
    const Color B = bitmap ? 0xffbb0a09 : 0xff090abb;
    const Color L = bitmap ? 0xff10a0fc : 0xfffca010;
    std::vector<Color> pixels(8, 0x12345678);
    Surface surface{reinterpret_cast<Byte*>(pixels.data()), 4, 2, 16};
    Bytes indices(8);
    auto draw = [&](int i, int ms, std::initializer_list<Color> expected) {
        check(gif->decode(i, indices.data(), indices.size()) == ms, "frame delay");
        check(gif->draw(i, indices.data(), indices.size(), surface, 1), "draw frame");
        check(pixels == std::vector<Color>(expected), "animation canvas");
    };
    draw(0, 100, {R,B,B,B, B,B,B,B});
    gif->setBackground(C);
    draw(1, 70,  {C,L,B,B, B,B,B,B}); // disposal 2 clears frame 0; local palette + transparent hole
    draw(2, 20,  {C,C,B,B, B,B,B,G}); // restore frame 1's original pixels, including row 1
    draw(3, 100, {C,C,K,B, B,B,B,B}); // restore the second consecutive disposal-3 frame
    draw(4, 100, {C,C,K,B, R,B,B,B});
    draw(5, 100, {C,C,K,G, B,B,B,B}); // restore frame 4 to the pixels from before it was drawn
    draw(0, 100, {R,C,C,C, C,C,C,C}); // starting a new loop clears the whole canvas
}

void repeatCounts() {
    for (int repeats : {-1, 0, 1, 65535}) {
        Bytes file = header(2, 1, {1,1,1, 2,2,2}, 0);
        if (repeats >= 0) {
            add(file, {0x21,0xff,11,'A','N','I','M','E','X','T','S','1','.','0',3,1});
            u16(file, repeats);
            file.push_back(0);
        }
        frame(file, {0,0,2,1}, literals({1,0}));
        file.push_back(0x3b);
        auto gif = Image::open(std::move(file), false);
        const int expected = repeats < 0 ? 0 : (repeats == 0 ? -1 : repeats);
        check(gif && gif->repeatCount() == expected, "no loop, infinite and finite repeats");
    }
}

void interlace() {
    Bytes grayscale;
    for (Byte i = 0; i < 64; ++i) add(grayscale, {i,i,i});
    Bytes indices;
    // Explicit GIF transmission order for a nine-row interlaced rectangle.
    for (int y : {0,8,4,2,6,1,3,5,7})
        for (int x = 0; x < 7; ++x) indices.push_back(Byte(1 + 7*y + x));
    Bytes file = header(9, 11, {}, 0);
    frame(file, {1,1,7,9}, literals(indices, 6), grayscale, true);
    file.push_back(0x3b);
    auto gif = Image::open(std::move(file), false);
    Bytes decoded(99, 200);
    check(gif && gif->decode(0, decoded.data(), decoded.size()) == 100 &&
          decoded[63] == 200 && std::equal(indices.begin(), indices.end(), decoded.begin()),
          "decode retains interlaced file order and respects frame area");
    constexpr Color padding = 0xabcdef01;
    for (int sample : {1,2,4}) {
        int w = 9 / sample, h = 11 / sample, pitch = w + 2;
        std::vector<Color> pixels(pitch * (h + 1), padding);
        Surface s{reinterpret_cast<Byte*>(pixels.data()), std::size_t(w), std::size_t(h + 1),
                  std::size_t(pitch) * 4};
        check(gif->draw(0, decoded.data(), decoded.size(), s, sample), "draw interlaced sample");
        for (int dy = 0; dy <= h; ++dy) for (int dx = 0; dx < pitch; ++dx) {
            int x = (dx + 1) * sample - 1, y = (dy + 1) * sample - 1;
            Color expected = 0; // no global palette -> zero initial background
            if (dy == h || dx >= w) expected = padding;
            else if (x >= 1 && x <= 7 && y >= 1 && y <= 9)
                expected = 0xff000000u | (1 + 7 * (y - 1) + x - 1) * 0x010101u;
            check(pixels[dy*pitch + dx] == expected, "interlaced sampled pixel or padding");
        }
    }
}

void boundedEdges() {
    Bytes file = header(3, 3, {1,1,1, 2,2,2, 3,3,3, 4,4,4}, 0);
    file[4] = '7'; // GIF87a
    frame(file, {1,1,4,3}, literals({1,2,3,0, 3,2,1,0, 0,1,2,3}));
    auto gif = Image::open(file, false);
    Bytes indices(10, 254);
    check(gif && gif->decode(0, indices.data(), indices.size()) == 100 && indices[9] == 254,
          "clip decoded indices to screen area");
    const Color A = 0xff010101, B = 0xff020202, C = 0xff030303, D = 0xff040404;
    std::vector<Color> pixels(9);
    Surface s{reinterpret_cast<Byte*>(pixels.data()), 3, 3, 12};
    check(gif->draw(0, indices.data(), indices.size(), s, 1) &&
          pixels == std::vector<Color>({A,A,A, A,B,C, A,D,C}), "rect clipping, original row pitch");
    check(!gif->draw(0, indices.data(), 8, s, 1) && !gif->draw(0, indices.data(), 9, s, 0),
          "insufficient source or invalid sampling");

    Bytes shortFrame = header(3, 2, {1,2,3, 4,5,6, 7,8,9, 10,11,12}, 0);
    gce(shortFrame, 2, 0, 2);
    frame(shortFrame, {0,0,3,2}, literals({1}));
    frame(shortFrame, {0,0,3,2}, literals({3}));
    gif = Image::open(std::move(shortFrame), false);
    indices.assign(6, 77);
    check(gif && gif->decode(0, indices.data(), 5) == 0 && indices == Bytes(6,77),
          "short destination fails before writing");
    check(gif->decode(0, indices.data(), 6) == 20 && indices == Bytes({1,2,2,2,2,2}),
          "short transparent decode fills with transparent index");
    check(gif->decode(1, indices.data(), 6) == 100 && indices == Bytes({3,2,2,2,2,2}),
          "short opaque decode leaves the unused part of caller's buffer alone");
}

void paletteSwitches() {
    Bytes global(256 * 3), local(256 * 3);
    auto set = [](Bytes& p, int i, Byte r, Byte g, Byte b) {
        p[3*i] = r; p[3*i+1] = g; p[3*i+2] = b;
    };
    set(global, 17, 10,20,30); set(global, 255, 0x10,0x20,0xa0);
    set(global, 7, 0x24,0x79,0xba); set(local, 7, 0x33,0x55,0x77);
    Bytes file = header(6, 3, global, 17);
    frame(file, {1,1,4,1}, literals({0,0,0,255}, 8)); // full opaque table, nonzero origin
    gce(file, 10, 1, 255);
    frame(file, {3,1,2,1}, literals({7,255}, 8), local);
    frame(file, {4,1,3,1}, literals({7,255,0}, 8)); // global again, clipped on the right
    auto gif = Image::open(std::move(file), false);
    check(gif && gif->count() == 3, "palette switching index");
    constexpr unsigned stride = 27; // deliberately unaligned rows and non-pixel padding
    Bytes bytes(2 + 3*stride, 0xa5), expected = bytes, decoded(18);
    Surface surface{bytes.data()+1, 6, 3, stride};
    auto expectPixel = [&](int x, int y, Color c) {
        std::memcpy(expected.data()+1+y*stride+4*x, &c, 4);
    };
    for (int y = 0; y < 3; ++y) for (int x = 0; x < 6; ++x) expectPixel(x,y,0xff0a141e);
    for (int n = 0; n < 3; ++n) {
        if (!n) {
            for (int x = 1; x <= 3; ++x) expectPixel(x,1,0xff000000);
            expectPixel(4,1,0xff1020a0);
        } else if (n == 1) {
            expectPixel(3,1,0xff335577); // index 255 must leave x=4 untouched
        } else {
            expectPixel(4,1,0xff2479ba); expectPixel(5,1,0xff1020a0);
        }
        check(gif->decode(n, decoded.data(), decoded.size()) == 100 &&
              gif->draw(n, decoded.data(), decoded.size(), surface, 1) && bytes == expected,
              "global/local/global with full palette, clipping, transparency and padded stride");
    }

    const Bytes two{17,34,51, 68,85,102};
    file = header(3, 1, {}, 0);
    frame(file, {0,0,3,1}, literals({0,1,0}), two);
    frame(file, {0,0,3,1}, literals({0,0,0}));       // neither global nor local table
    frame(file, {0,0,3,1}, literals({2,0,3}), two);  // invalid indices on either side
    gif = Image::open(std::move(file), false);
    std::array<Color, 3> pixels{};
    surface = {reinterpret_cast<Byte*>(pixels.data()), 3, 1, 12};
    auto draw = [&](int i) {
        check(gif && gif->decode(i, decoded.data(), decoded.size()) == 100, "two-color frame decode");
        return gif->draw(i, decoded.data(), decoded.size(), surface, 1);
    };
    constexpr Color a = 0xff112233, b = 0xff445566;
    check(draw(0) && pixels == std::array<Color, 3>{a,b,a}, "local-only palette");
    check(!draw(1) && pixels == std::array<Color, 3>{a,b,a}, "missing table must not reuse prior local table");
    check(draw(2) && pixels == std::array<Color, 3>{a,a,a}, "out-of-table indices preserve canvas");
}

void referencePixels(const char* imagePath, const char* rgbPath) {
    auto read = [](const char* path) -> Bytes {
        std::ifstream stream(path, std::ios::binary);
        check(bool(stream), "open reference fixture");
        return {std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>()};
    };
    auto gif = Image::open(read(imagePath), false);
    check(gif && gif->count() == 1, "independently encoded single frame");
    auto rgb = read(rgbPath);
    Bytes indices(std::size_t(gif->width()) * gif->height());
    check(rgb.size() == indices.size() * 3 && gif->decode(0, indices.data(), indices.size()) > 0,
          "independent source size and frame decode");
    for (int sample : {1,2,4,8}) {
        int w = gif->width() / sample, h = gif->height() / sample;
        std::vector<Color> pixels(std::size_t(w) * h);
        Surface s{reinterpret_cast<Byte*>(pixels.data()), std::size_t(w), std::size_t(h), std::size_t(w)*4};
        check(gif->draw(0, indices.data(), indices.size(), s, sample), "draw independent fixture");
        for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
            std::size_t pos = (std::size_t((y+1)*sample-1) * gif->width() + (x+1)*sample-1) * 3;
            Color expected = 0xff000000u | (Color(rgb[pos]) << 16) | (Color(rgb[pos+1]) << 8) | rgb[pos+2];
            check(pixels[std::size_t(y)*w+x] == expected, "independent RGB comparison");
        }
    }
    std::puts("GIF codec: independent source pixels matched at samples 1, 2, 4, 8");
}
} // namespace

int main(int argc, char** argv) {
    check(argc == 1 || argc == 3, "usage: gif_codec_test [image.gif source.rgb]");
    dictionary();
    animation(false);
    animation(true);
    repeatCounts();
    interlace();
    boundedEdges();
    paletteSwitches();
    std::puts("GIF codec: dictionary, frame indexing, both color orders, canvas and bounds passed");
    if (argc == 3) referencePixels(argv[1], argv[2]);
}
