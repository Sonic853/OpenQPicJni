"""Small executable specification derived from libqpicjni156.so static analysis.

Not original source, not a JNI implementation. Inputs here are raw byte strings.
See analysis/native/REPORT.md for addresses and limitations.
"""


def extension_key(extension: bytes, abi: str = "x86") -> int:
    """OR 0x20 and pack <=4 chars; x86 sign-extends char, ARM zero-extends."""
    if abi not in ("x86", "armeabi"):
        raise ValueError("unsupported ABI")
    key = 0
    for index, value in enumerate(extension[:4]):
        value |= 0x20
        if abi == "x86" and value >= 128:
            value -= 256
        key |= value << (8 * index)
    return key & 0xFFFFFFFF


def parse_extensions(configuration: bytes, abi: str = "x86") -> dict[int, str]:
    """Model fsInitExtensions' /Ijpg/Vmp4 protocol; earliest duplicate wins."""
    result = {}
    # Text before the first slash is not an entry.
    for token in configuration.split(b"/")[1:]:
        if len(token) >= 2 and token[:1] in (b"I", b"V"):
            result.setdefault(extension_key(token[1:], abi), chr(token[0]))
    return result


def classify_filename(filename: bytes, mapping: dict[int, str],
                      abi: str = "x86") -> str | None:
    dot = filename.rfind(b".")
    if dot < 0:
        return None
    extension = filename[dot + 1:]
    # The query rejects suffixes longer than four even though initialization truncates.
    if not 1 <= len(extension) <= 4:
        return None
    return mapping.get(extension_key(extension, abi))


def visible_name(filename: bytes, flags: int) -> bool:
    return (filename not in (b".", b"..") and
            (not filename.startswith(b".") or bool(flags & 0x02)))


def orientation_for_degrees(degrees: int) -> int:
    """Observed (jint + 360) % 360, C signed remainder, then 90/180/270 switch."""
    signed = ((degrees + 360 + (1 << 31)) & 0xFFFFFFFF) - (1 << 31)
    normalized = abs(signed) % 360
    if signed < 0:
        normalized = -normalized
    return {90: 6, 180: 3, 270: 8}.get(normalized, 1)


def degrees_for_orientation(orientation: int) -> int:
    """exifGetInfo(handle, 4); mirrored orientations are not represented."""
    return {3: 180, 6: 90, 8: 270}.get(orientation, 0)
