"""Optional provenance check: regenerate only the supplemental sources from known original ELF32s."""

import argparse
import json
from pathlib import Path
import re
import struct
import sys

sys.dont_write_bytecode = True
import rebuild as r


def capture_layout(abi, doc, raw):
    h = r.EH.unpack_from(raw)
    r.check(h[:4] == (r.IDENT, 3, doc["machine"], 1), "expected stable ELF32 LE ET_DYN")
    r.check((h[8], h[9], h[11], h[12]) == (r.EH.size, r.PH.size, r.SH.size, len(doc["sections"])),
            "unexpected ELF header/table dimensions")
    ph = [dict(zip(r.PH_FIELDS, r.PH.unpack_from(raw, h[5] + i * r.PH.size))) for i in range(h[10])]
    sections = {s["name"]: s for s in doc["sections"]}
    for i, s in enumerate(doc["sections"]):
        r.check(tuple(s[k] for k in r.SH_FIELDS) == r.SH.unpack_from(raw, h[6] + i * r.SH.size),
                f"portable section header {i} disagrees with original")

    def section(name):
        s = sections[name]
        return raw[s["offset"]:s["offset"] + s["size"]]

    tags = {v: k for k, v in r.DYNAMIC.items()}
    dynstr = section(".dynstr")
    dynamic = [[tags[tag], dynstr[val:dynstr.index(b"\0", val)].decode("ascii") if tag in (1, 14) else hex(val)]
               for tag, val in r.PAIR.iter_unpack(section(".dynamic"))]
    types = {v: k for k, v in r.REL_TYPES[abi].items()}
    syms = doc["symbol_tables"][".dynsym"]
    rel = {s["name"]: [[hex(va), types[info & 0xff], syms[info >> 8]["name"]]
                       for va, info in r.PAIR.iter_unpack(section(s["name"]))]
           for s in doc["sections"] if s["type"] == 9}
    word_tables = {name: [hex(v) for v, in r.WORD.iter_unpack(section(name))]
                   for name in sections if name in r.WORD_TABLES}
    return {"phoff": h[5], "shoff": h[6], "flags": h[7], "program_headers": ph,
            "sysv_buckets": r.WORD.unpack_from(section(".hash"))[0], "dynamic": dynamic,
            "relocations": rel, "word_tables": word_tables}


def split_range(raw, region, start, end):
    def chunks(a, b):
        for off in range(a, b, 32):
            part = raw[off:min(b, off + 32)]
            yield off, len(part), "hex" if any(part) else "zero", part.hex() if any(part) else "-"

    if region.name in (".ARM.exidx", ".ARM.extab", ".eh_frame_hdr"):
        for i in range(start, end, 32):
            part = raw[i:min(end, i + 32)]
            yield i, len(part), "le32", " ".join(f"{v:08x}" for v, in r.WORD.iter_unpack(part))
    elif not any(raw[start:end]):
        yield start, end - start, "zero", "-"
    elif region.name in (".rodata", ".data", ".comment", ".interp", ".note.gnu.gold-version"):
        # Display printable NUL-terminated spans and long zero runs; this is a storage notation.
        pos = start
        for m in re.compile(rb"\x00{8,}|[ -~]{3,}\x00").finditer(raw, start, end):
            yield from chunks(pos, m.start())
            s = m.group()
            if s[0] == 0:
                yield m.start(), len(s), "zero", "-"
            else:
                yield m.start(), len(s), "cstring", json.dumps(s[:-1].decode("ascii"))
            pos = m.end()
        yield from chunks(pos, end)
    else:
        yield from chunks(start, end)


def pretty(value, depth=0):
    """Keep short records on one line in the portable JSON source."""
    short = json.dumps(value, ensure_ascii=True)
    if len(short) <= 142 or not isinstance(value, (dict, list)):
        return short
    if isinstance(value, dict):
        left, right = "{", "}"
        entries = (json.dumps(k) + ": " + pretty(v, depth + 1) for k, v in value.items())
    else:
        left, right = "[", "]"
        entries = (pretty(v, depth + 1) for v in value)
    indent = "  " * (depth + 1)
    return left + "\n" + ",\n".join(indent + e for e in entries) + "\n" + "  " * depth + right


def capture(abi, docs, original_root):
    raw = (original_root / abi / r.LIB).read_bytes()
    r.check(r.sha(raw) == r.TARGETS[abi][3], f"{abi}: reference is not the stable release")
    doc = r.load_doc(docs, abi)
    layout = capture_layout(abi, doc, raw)
    img = r.Image(abi, doc, layout, witness=raw)
    # Every table and every individual ASM row must match the original here. Only their complement
    # is available to the range extractor; it cannot substitute raw bytes for a failing instruction.
    r.emit_tables(img)
    layout["listings"] = r.emit_listings(img, docs)
    lines = [r.RANGE_HEADER]
    for region, start, end in img.missing_ranges():
        for off, size, encoding, value in split_range(raw, region, start, end):
            lines.append(f"{region.name}\t{off:#06x}\t{size}\t{encoding}\t{value}")
    ranges = "\n".join(lines) + "\n"
    r.apply_ranges(img, ranges)
    img.finish()
    r.check(img.data == raw, f"{abi}: complete byte comparison failed")
    return {f"{abi}.layout.json": pretty(layout) + "\n", f"{abi}.ranges.tsv": ranges}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("original_root", type=Path, help=f"directory containing x86/{r.LIB} and armeabi/{r.LIB}")
    parser.add_argument("--abi", choices=r.TARGETS, help="default: both stable ABIs")
    parser.add_argument("--docs", type=Path, default=r.DOCS)
    parser.add_argument("--check", action="store_true", help="also compare generated sources with sources/")
    args = parser.parse_args()
    out = r.HERE / "build" / "captured"
    for abi in ([args.abi] if args.abi else r.TARGETS):
        files = capture(abi, args.docs, args.original_root)
        for name, text in files.items():
            if args.check:
                r.check((r.HERE / "sources" / name).read_text(encoding="utf-8") == text,
                        f"regenerated source differs: {name}")
            out.mkdir(parents=True, exist_ok=True)
            (out / name).write_bytes(text.encode("utf-8"))
        print(f"{abi}: all ASM rows, structured tables and residual ranges match original; "
              f"{r.TARGETS[abi][3]}; supplemental sources -> {out}")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError, struct.error) as error:
        raise SystemExit(f"capture failed: {error}") from None
