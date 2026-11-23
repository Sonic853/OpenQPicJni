"""Static-derived GIF-mode LZW model, not a recovered full GIF library.

Derived from x86 ff_lzw_decode_init@0x6520, ff_lzw_decode@0x65f0 and
ARM counterparts @0x4a80/@0x4af4 (Thumb bit removed).
Implements valid GIF streams, resumable output, Clear/End, KwKwK and 12-bit growth.
Malformed framing is deliberately bounded more strictly than the shipped C++.
No target binary is imported, loaded, emulated, or executed.
"""


class GifLzwDecoder:
    def __init__(self, image_data: bytes):
        if not image_data or not 1 <= image_data[0] <= 11:
            raise ValueError("minimum code size must be 1..11")
        self.minimum = image_data[0]
        self.clear = 1 << self.minimum
        self.end = self.clear + 1
        self.data = image_data
        self.position = 1
        self.block_remaining = 0
        self.bits = 0
        self.bit_count = 0
        self.finished = False
        self.pending = b""
        self._clear_dictionary()

    def _clear_dictionary(self):
        self.width = self.minimum + 1
        self.next_code = self.clear + 2
        self.table = {}
        self.previous = None

    def _byte(self):
        if self.position >= len(self.data):
            return None
        if self.block_remaining == 0:
            self.block_remaining = self.data[self.position]
            self.position += 1
            if self.block_remaining == 0:
                return None
        if self.position >= len(self.data):
            return None
        result = self.data[self.position]
        self.position += 1
        self.block_remaining -= 1
        return result

    def _code(self):
        while self.bit_count < self.width:
            value = self._byte()
            if value is None:
                return None
            self.bits |= value << self.bit_count
            self.bit_count += 8
        result = self.bits & ((1 << self.width) - 1)
        self.bits >>= self.width
        self.bit_count -= self.width
        return result

    def read(self, count: int) -> bytes:
        if count < 0:
            raise ValueError("negative output count")
        output = bytearray()
        while len(output) < count:
            if self.pending:
                amount = min(count - len(output), len(self.pending))
                output.extend(self.pending[:amount])
                self.pending = self.pending[amount:]
                continue
            if self.finished:
                break
            code = self._code()
            if code is None or code == self.end:
                self.finished = True
                break
            if code == self.clear:
                self._clear_dictionary()
                continue
            if code < self.clear:
                # Original stores literals through an unsigned-char output pointer.
                phrase = bytes((code & 255,))
            elif code in self.table:
                phrase = self.table[code]
            elif code == self.next_code and self.previous is not None:
                phrase = self.previous + self.previous[:1]
            else:
                self.finished = True
                break
            if self.previous is not None and self.next_code < (1 << self.width):
                self.table[self.next_code] = self.previous + phrase[:1]
                self.next_code += 1
            if self.next_code >= (1 << self.width) and self.width < 12:
                self.width += 1
            self.previous = phrase
            self.pending = phrase
        return bytes(output)


def decode_indices(image_data: bytes, pixel_count: int) -> bytes:
    return GifLzwDecoder(image_data).read(pixel_count)
