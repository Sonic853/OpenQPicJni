"""Tests exercise only the specification models; never the original .so."""
import unittest

from gif_lzw_spec import GifLzwDecoder, decode_indices
from scanner_spec import (
    classify_filename, degrees_for_orientation, extension_key,
    orientation_for_degrees, parse_extensions, visible_name,
)


def pack_codes(codes_and_widths, block_size=255, minimum=2):
    """Test fixture builder: widths are explicit, independent of decoder state."""
    bits = 0
    shift = 0
    for code, width in codes_and_widths:
        if not 0 <= code < 1 << width:
            raise ValueError("fixture code exceeds width")
        bits |= code << shift
        shift += width
    raw = bits.to_bytes((shift + 7) // 8, "little")
    framed = bytearray((minimum,))
    for offset in range(0, len(raw), block_size):
        block = raw[offset:offset + block_size]
        framed.append(len(block))
        framed.extend(block)
    framed.append(0)
    return bytes(framed)


class ScannerSpecTests(unittest.TestCase):
    def test_packed_key(self):
        self.assertEqual(extension_key(b"JPG"), 0x0067706A)
        self.assertEqual(extension_key(b"JPEG"), 0x6765706A)

    def test_protocol_and_first_duplicate(self):
        mapping = parse_extensions(b"ignored/Ijpg/VMP4/Vjpg/iPNG/Xwebp/Ijpeg")
        self.assertEqual(classify_filename(b"photo.JPG", mapping), "I")
        self.assertEqual(classify_filename(b"movie.mp4", mapping), "V")
        self.assertEqual(classify_filename(b"photo.JPEG", mapping), "I")
        self.assertIsNone(classify_filename(b"photo.png", mapping))
        self.assertIsNone(classify_filename(b"no_suffix", mapping))

    def test_config_truncates_query_does_not(self):
        mapping = parse_extensions(b"/Iabcdef")
        self.assertEqual(classify_filename(b"x.abcd", mapping), "I")
        self.assertIsNone(classify_filename(b"x.abcdef", mapping))

    def test_not_unicode_or_locale_lowercase(self):
        self.assertEqual(extension_key(b"["), extension_key(b"{"))

    def test_abi_char_signedness(self):
        self.assertEqual(extension_key(b"\x80", "x86"), 0xFFFFFFA0)
        self.assertEqual(extension_key(b"\x80", "armeabi"), 0x000000A0)
        with self.assertRaises(ValueError):
            extension_key(b"jpg", "arm64-v8a")

    def test_hidden(self):
        self.assertFalse(visible_name(b".photo.jpg", 0))
        self.assertTrue(visible_name(b".photo.jpg", 2))
        self.assertFalse(visible_name(b".", 2))
        self.assertFalse(visible_name(b"..", 2))
        self.assertTrue(visible_name(b"photo.jpg", 0))

    def test_orientation(self):
        self.assertEqual([orientation_for_degrees(n) for n in (0, 90, 180, 270)],
                         [1, 6, 3, 8])
        self.assertEqual(orientation_for_degrees(-90), 8)
        self.assertEqual(orientation_for_degrees(-450), 1)  # only adds 360 once
        self.assertEqual(orientation_for_degrees(45), 1)
        self.assertEqual([degrees_for_orientation(n) for n in range(1, 9)],
                         [0, 0, 180, 0, 0, 90, 0, 270])


class GifLzwSpecTests(unittest.TestCase):
    def test_known_single_pixel_bytes(self):
        # Common 1x1 GIF image-data payload: min=2, len=2, Clear/0/End.
        self.assertEqual(decode_indices(bytes.fromhex("02 02 44 01 00"), 10), b"\x00")

    def test_dictionary_kwkwk_and_width_growth(self):
        fixture = pack_codes([(4, 3), (0, 3), (1, 3), (6, 3), (8, 4), (5, 4)])
        self.assertEqual(decode_indices(fixture, 100), b"\x00\x01\x00\x01\x00\x01\x00")

    def test_subblock_boundary_does_not_reset_bits(self):
        fixture = pack_codes([(4, 3), (0, 3), (1, 3), (6, 3), (8, 4), (5, 4)], 1)
        self.assertEqual(decode_indices(fixture, 100), b"\x00\x01\x00\x01\x00\x01\x00")

    def test_resumable_pending_phrase(self):
        fixture = pack_codes([(4, 3), (0, 3), (1, 3), (6, 3), (8, 4), (5, 4)])
        decoder = GifLzwDecoder(fixture)
        self.assertEqual(decoder.read(3), b"\x00\x01\x00")
        self.assertEqual(decoder.read(2), b"\x01\x00")
        self.assertEqual(decoder.read(100), b"\x01\x00")
        self.assertEqual(decoder.read(1), b"")

    def test_clear_resets_width_and_dictionary(self):
        fixture = pack_codes([(4, 3), (0, 3), (1, 3), (6, 3), (4, 4),
                              (2, 3), (3, 3), (5, 3)])
        self.assertEqual(decode_indices(fixture, 100), bytes((0, 1, 0, 1, 2, 3)))

    def test_stop_at_pixel_limit(self):
        fixture = pack_codes([(4, 3), (0, 3), (1, 3), (6, 3), (8, 4), (5, 4)])
        self.assertEqual(decode_indices(fixture, 2), b"\x00\x01")

    def test_invalid_future_code_stops(self):
        fixture = pack_codes([(4, 3), (0, 3), (7, 3)])
        self.assertEqual(decode_indices(fixture, 10), b"\x00")

    def test_terminated_and_truncated_streams_are_bounded(self):
        self.assertEqual(decode_indices(b"\x02\x00", 20), b"")
        self.assertEqual(decode_indices(b"\x02\x01", 20), b"")
        self.assertEqual(decode_indices(b"\x02\x01\x04", 20), b"\x00")
        with self.assertRaises(ValueError):
            decode_indices(b"\x0c\x00", 1)
        with self.assertRaises(ValueError):
            decode_indices(b"", 1)

    def test_twelve_bit_ceiling_and_reset(self):
        # Literal-only fixture traverses every width. Width schedule is explicit.
        schedule = [(4, 3)]
        expected = bytearray()
        for index in range(4096):
            next_before = 6 + max(index - 1, 0)
            width = min(12, max(3, next_before.bit_length()))
            schedule.append((index & 3, width))
            expected.append(index & 3)
        schedule.extend([(4, 12), (3, 3), (5, 3)])
        expected.append(3)
        self.assertEqual(decode_indices(pack_codes(schedule, 17), len(expected) + 1),
                         bytes(expected))


if __name__ == "__main__":
    unittest.main(verbosity=2)
