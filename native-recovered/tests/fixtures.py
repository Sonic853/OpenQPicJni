"""Small, deterministic, valid media for the on-device JNI comparison."""
import base64
import struct
from pathlib import Path


# A complete 8x6 RGB JPEG including Huffman tables, scan and EOI.
JPEG = base64.b64decode(
    "/9j/4AAQSkZJRgABAQAAAQABAAD/2wBDAAUDBAQEAwUEBAQFBQUGBwwIBwcHBw8LCwkMEQ8S"
    "EhEPERETFhwXExQaFRERGCEYGh0dHx8fExciJCIeJBweHx7/2wBDAQUFBQcGBw4ICA4eFBEU"
    "Hh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh4eHh7/wAAR"
    "CAAGAAgDASIAAhEBAxEB/8QAFQABAQAAAAAAAAAAAAAAAAAAAAb/xAAUEAEAAAAAAAAAAAAAAAAA"
    "AAAA/8QAFQEBAQAAAAAAAAAAAAAAAAAABQb/xAAUEQEAAAAAAAAAAAAAAAAAAAAA/9oADAMBAAIR"
    "AxEAPwCZAOp9/9k=")


def app1(payload):
    return b"\xff\xe1" + struct.pack(">H", len(payload) + 2) + payload


def metadata(order, orientation=True):
    """Four TIFF directories, out-of-line ASCII/rational values and a JPEG thumbnail."""
    def pack(fmt, *args):
        return struct.pack(order + fmt, *args)

    directories = [
        [(0x010F, 2, 9, b"CamWorks\0"), (0x0110, 2, 9, b"GT-I8190\0"),
         (0x8769, 4, 1, "exif"), (0x8825, 4, 1, "gps")],
        [(0x829A, 5, 1, pack("II", 1, 125)), (0x8827, 3, 1, pack("H", 640)),
         (0x9204, 10, 1, pack("ii", -1, 2)), (0xA002, 4, 1, pack("I", 8)),
         (0xC010, 7, 5, b"raw\x12\x34"), (0xC011, 9, 1, pack("i", -257)),
         (0xC012, 11, 1, pack("f", 12.5)), (0xC013, 12, 1, pack("d", 21.5))],
        [(1, 2, 2, b"N\0"), (2, 5, 3, pack("IIIIII", 52, 1, 31, 1, 9, 2))],
        [(0x0103, 3, 1, pack("H", 6)), (0x0201, 4, 1, "thumbnail"),
         (0x0202, 4, 1, pack("I", len(JPEG)))],
    ]
    if orientation:
        directories[0].insert(2, (0x0112, 3, 1, pack("H", 6)))
    offsets = {}
    end = 8
    for name, directory in zip(("ifd0", "exif", "gps", "ifd1"), directories):
        offsets[name] = end
        end += 6 + len(directory) * 12
    payload = bytearray(end)
    payload[:8] = (b"II" if order == "<" else b"MM") + pack("HI", 42, 8)
    for i, (name, directory) in enumerate(zip(offsets.copy(), directories)):
        pos = offsets[name]
        payload[pos:pos + 2] = pack("H", len(directory))
        pos += 2
        for tag, typ, count, value in directory:
            if value == "thumbnail":
                value = pack("I", len(payload))
                payload.extend(JPEG)
            elif isinstance(value, str):
                value = pack("I", offsets[value])
            elif len(value) > 4:
                start = len(payload)
                payload += value
                if len(payload) % 2:
                    payload += b"\0"
                value = pack("I", start)
            payload[pos:pos + 12] = pack("HHI", tag, typ, count) + value.ljust(4, b"\0")
            pos += 12
        payload[pos:pos + 4] = pack("I", offsets["ifd1"] if i == 0 else 0)
    return app1(b"Exif\0\0" + payload)


def gif_frame(x, y, w, h, indices, delay, disposal, transparent=False,
              local_palette=b"", interlace=False):
    # A clear between literals keeps the code width at 3 regardless of palette indices.
    codes = [v for idx in indices for v in (4, idx)] + [5]
    data = sum(code << (3 * i) for i, code in enumerate(codes)).to_bytes((3 * len(codes) + 7) // 8, "little")
    # Small sub-blocks deliberately straddle code boundaries.
    blocks = b"".join(bytes([len(data[i:i+3])]) + data[i:i+3] for i in range(0, len(data), 3))
    return (b"\x21\xf9\x04" + bytes([disposal << 2 | int(transparent)])
            + struct.pack("<H", delay) + b"\0\0,"
            + struct.pack("<HHHHB", x, y, w, h, (0x81 if local_palette else 0) | (0x40 if interlace else 0))
            + local_palette + b"\x02" + blocks + b"\0")


def write_fixtures(out: Path):
    out.mkdir(parents=True, exist_ok=True)
    (out / "plain.jpg").write_bytes(JPEG)
    xmp = app1(b"http://ns.adobe.com/xap/1.0/\0"
               b"<rdf:Description xmlns:GPano=\"http://ns.google.com/photos/1.0/panorama/\"/>")
    for name, order, orientation in [("little", "<", True), ("big", ">", True), ("no-tag", "<", False)]:
        (out / (name + ".jpg")).write_bytes(JPEG[:2] + metadata(order, orientation) + xmp + JPEG[2:])
    (out / "offset.jpg").write_bytes(b"container" + JPEG)
    palette = bytes.fromhex("102030 d01023 30b070 2060d0")
    alt = bytes.fromhex("ffffff ffb100 10aaff bd0090")
    header = b"GIF89a" + struct.pack("<HHBBB", 8, 8, 0x81, 2, 0) + palette
    content = (header + b"\x21\xfe\x04Note\0"
               + gif_frame(0, 0, 8, 8, [(x+y) % 4 for y in (0,4,2,6,1,3,5,7) for x in range(8)],
                           1, 2, interlace=True)
               + gif_frame(1, 1, 3, 3, [0,1,0,2,3,2,0,1,0], 12, 3, True, alt)
               + gif_frame(4, 2, 4, 2, [3,1,1,3,2,0,0,2], 3, 1, True)
               + b";")
    (out / "frames.gif").write_bytes(content)
    # Clear, 0, 1, 6, 8, End: one dictionary reference and one KwKwK, growing to 4 bits.
    bits = (4 | (1 << 6) | (6 << 9) | (8 << 12) | (5 << 16)).to_bytes(3, "little")
    (out / "dictionary.gif").write_bytes(b"GIF87a" + struct.pack("<HHBBB", 7, 1, 0x81, 0, 0)
        + palette + b"," + struct.pack("<HHHHB", 0, 0, 7, 1, 0) + b"\x02\x03" + bits + b"\0;")
    # A valid literal stream that grows all the way to 12 bits, then clears.
    codes = [(4, 3)]
    for length in (4096, 704):
        for i in range(length):
            width = min(12, max(3, (6 + max(0, i - 1)).bit_length()))
            codes.append((i % 4, width))
        codes.append((4 if length == 4096 else 5, min(12, (5 + length).bit_length())))
    acc = nbits = 0
    data = bytearray()
    for code, width in codes:
        acc |= code << nbits
        nbits += width
        while nbits >= 8:
            data.append(acc & 255)
            acc >>= 8
            nbits -= 8
    if nbits:
        data.append(acc)
    blocks = b"".join(bytes([len(data[i:i+191])]) + data[i:i+191] for i in range(0, len(data), 191))
    (out / "wide.gif").write_bytes(b"GIF89a" + struct.pack("<HHBBB", 80, 60, 0x81, 0, 0)
        + palette + b"," + struct.pack("<HHHHB", 0, 0, 80, 60, 0) + b"\x02" + blocks + b"\0;")
