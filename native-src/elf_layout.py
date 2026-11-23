"""Check the loadable layout of this Android ARM64 shared library, without running it."""
import struct


PAGE_BYTES = 16 * 1024


def arm64_page_layout(elf):
    if (len(elf) < 64 or elf[:6] != b"\x7fELF\x02\x01"
            or struct.unpack_from("<HH", elf, 16) != (3, 183)):  # ET_DYN, EM_AARCH64
        raise ValueError("expected a little-endian AArch64 ELF64 shared library")
    phoff, = struct.unpack_from("<Q", elf, 32)
    stride, count = struct.unpack_from("<HH", elf, 54)
    if stride < 56 or phoff + stride * count > len(elf):
        raise ValueError("invalid ELF64 program headers")
    alignments, writable, relro = [], [], []
    for i in range(count):
        kind, flags, offset, va, _, _, memsz, align = struct.unpack_from("<II6Q", elf, phoff + i*stride)
        if kind == 1:  # PT_LOAD
            if align < PAGE_BYTES or align & (align - 1) or (va - offset) % align:
                raise ValueError(f"PT_LOAD at {va:#x} cannot be mapped on 16 KB pages (align={align:#x})")
            alignments.append(align)
            if flags & 2 and memsz:  # PF_W includes writable BSS
                writable.append((va, va + memsz))
        elif kind == 0x6474e552 and memsz:  # PT_GNU_RELRO
            relro.append((va, va + memsz))
    if not alignments or not relro:
        raise ValueError("expected PT_LOAD and GNU_RELRO in libqpicjni156.so")
    for start, end in relro:
        # The loader protects whole pages. Unaligned edges are fine if the
        # additional bytes on those pages don't belong to writable segments.
        for a, b in ((start & -PAGE_BYTES, start), (end, (end + PAGE_BYTES - 1) & -PAGE_BYTES)):
            if a < b and any(lo < b and a < hi for lo, hi in writable):
                raise ValueError(f"writable data shares a 16 KB page with GNU_RELRO [{start:#x}, {end:#x})")
    return {"page_bytes": PAGE_BYTES, "load_alignments": alignments,
            "relro_ends": [end for _, end in relro]}
