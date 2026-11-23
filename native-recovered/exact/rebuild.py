"""Rebuild the two stable ELF32 files from portable listings, ELF tables and named ranges."""

import argparse
from bisect import bisect_right
import csv
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import re
import struct


HERE = Path(__file__).resolve().parent
DOCS = HERE.parents[1] / "docs" / "analysis" / "native"
LIB = "libqpicjni156.so"
# Ghidra directory suffix, e_machine, file size, independent stable-file identity.
TARGETS = {
    "x86": ("x86", 3, 43152, "5277d455bff687ce8749709d22002dc84fcdbde951a9290c2e26fbaa268823df"),
    "armeabi": ("arm", 40, 35004, "e5fd228d0794f113b0988c1087bbdc297d48090732ae6867daa0095443da7340"),
}
EH = struct.Struct("<16sHHIIIIIHHHHHH")
PH = struct.Struct("<8I")
SH = struct.Struct("<10I")
SYM = struct.Struct("<IIIBBH")
PAIR = struct.Struct("<II")
WORD = struct.Struct("<I")
PH_FIELDS = "type offset vaddr paddr filesz memsz flags align".split()
SH_FIELDS = "name_offset type flags address offset size link info alignment entry_size".split()
IDENT = b"\x7fELF\x01\x01\x01" + bytes(9)
DYNAMIC = {
    "NULL": 0, "NEEDED": 1, "PLTRELSZ": 2, "PLTGOT": 3, "HASH": 4, "STRTAB": 5,
    "SYMTAB": 6, "RELA": 7, "STRSZ": 10, "SYMENT": 11, "SONAME": 14, "SYMBOLIC": 16,
    "REL": 17, "RELSZ": 18, "RELENT": 19, "PLTREL": 20, "JMPREL": 23, "INIT_ARRAY": 25,
    "FINI_ARRAY": 26, "INIT_ARRAYSZ": 27, "FINI_ARRAYSZ": 28, "FLAGS": 30,
    "RELCOUNT": 0x6ffffffa, "FLAGS_1": 0x6ffffffb,
}
REL_TYPES = {
    "x86": {"R_386_GLOB_DAT": 6, "R_386_JMP_SLOT": 7, "R_386_RELATIVE": 8},
    "armeabi": {"R_ARM_GLOB_DAT": 21, "R_ARM_JUMP_SLOT": 22, "R_ARM_RELATIVE": 23},
}
WORD_TABLES = {".init_array", ".fini_array", ".got", ".got.plt"}
INSN, TABLE, RESIDUAL = 1, 2, 3
RANGE_HEADER = "region\tfile_offset\tlength\tencoding\tvalue"
GAP = "<file-gap>"


def check(condition, message):
    if not condition:
        raise ValueError(message)


def sha(data):
    return hashlib.sha256(data).hexdigest()


def words(values):
    return b"".join(WORD.pack(v) for v in values)


def cstr(text):
    check("\0" not in text, "embedded NUL in string table value")
    return text.encode("ascii") + b"\0"


def load_doc(docs, abi):
    doc = json.loads((docs / f"elf-{abi}.json").read_text(encoding="utf-8"))
    _, machine, size, digest = TARGETS[abi]
    check((doc["machine"], doc["size"], doc["sha256"]) == (machine, size, digest),
          f"elf-{abi}.json identity does not match stable release")
    return doc  # Its historical 'path' field is never opened.


@dataclass(frozen=True)
class Region:
    name: str
    start: int
    end: int  # exclusive
    va: int = None  # sh_addr for allocated sections
    executable: bool = False


class Image:
    """Unique file ownership; an unwritten zero is still a missing byte."""

    def __init__(self, abi, doc, layout, witness=None):
        self.abi, self.doc, self.layout = abi, doc, layout
        self.ph = layout["program_headers"]
        self.sh = doc["sections"]
        self.sections = {s["name"]: s for s in self.sh}
        check(len(self.sections) == len(self.sh), "duplicate section name")
        self.data = bytearray(doc["size"])
        self.owner = bytearray(doc["size"])
        self.witness = witness  # Only the separate capture tool supplies this.
        ranges = [Region("<ehdr>", 0, EH.size),
                  Region("<phdr>", layout["phoff"], layout["phoff"] + PH.size * len(self.ph)),
                  Region("<shdr>", layout["shoff"], layout["shoff"] + SH.size * len(self.sh))]
        for s in self.sh:
            if s["type"] not in (0, 8) and s["size"]:  # SHT_NULL / SHT_NOBITS have no payload
                off = s["offset"]
                ranges.append(Region(s["name"], off, off + s["size"],
                                     s["address"] if s["flags"] & 2 else None, bool(s["flags"] & 4)))
        self.regions = []
        end = 0
        for r in sorted(ranges, key=lambda r: r.start):
            check(end <= r.start < r.end <= len(self.data), f"overlapping/out-of-file layout: {r}")
            if end < r.start:
                self.regions.append(Region(GAP, end, r.start))
            self.regions.append(r)
            end = r.end
        if end < len(self.data):
            self.regions.append(Region(GAP, end, len(self.data)))
        self.starts = [r.start for r in self.regions]

    def region(self, off, n):
        check(0 <= off < off + n <= len(self.data), f"invalid file range {off:#x}+{n:#x}")
        r = self.regions[bisect_right(self.starts, off) - 1]
        check(off + n <= r.end, f"range {off:#x}+{n:#x} crosses {r.name} boundary")
        return r

    def put(self, off, data, name, kind, source):
        end = off + len(data)
        check(self.region(off, len(data)).name == name, f"{source}: wrong owner for {off:#x}")
        prior = self.owner[off:end]
        if any(prior):
            at = next(i for i, v in enumerate(prior) if v)
            raise ValueError(f"{source}: overlapping claims at file {off + at:#x} "
                             f"(existing {self.data[off + at]:02x}, new {data[at]:02x})")
        if self.witness is not None and self.witness[off:end] != data:
            at = next(i for i, v in enumerate(data) if self.witness[off + i] != v)
            raise ValueError(f"{source}: encoding conflict at file {off + at:#x}, "
                             f"source {data[at]:02x}, original {self.witness[off + at]:02x}")
        self.data[off:end] = data
        self.owner[off:end] = bytes([kind]) * len(data)

    def table(self, name, data):
        r, = (r for r in self.regions if r.name == name)
        check(len(data) == r.end - r.start, f"wrong {name} length: {len(data)}")
        self.put(r.start, data, name, TABLE, name)

    def map_instruction(self, va, size, source):
        hits = [p for p in self.ph if p["type"] == 1 and p["vaddr"] <= va
                and va + size <= p["vaddr"] + p["filesz"]]
        check(len(hits) == 1 and hits[0]["flags"] & 1, f"{source}: no unique executable PT_LOAD for {va:#x}")
        p = hits[0]
        off = p["offset"] + va - p["vaddr"]
        r = self.region(off, size)
        check(r.executable and r.va is not None and r.va + off - r.start == va,
              f"{source}: executable section / PT_LOAD disagreement at ELF VA {va:#x}")
        return off, r.name

    def missing_ranges(self):
        for r in self.regions:
            pos = r.start
            while (start := self.owner.find(b"\0", pos, r.end)) != -1:
                pos = start + 1
                while pos < r.end and not self.owner[pos]:
                    pos += 1
                yield r, start, pos

    def finish(self):
        hole = next(self.missing_ranges(), None)
        if hole:
            r, start, end = hole
            raise ValueError(f"unclaimed file range {r.name} [{start:#x}, {end:#x})")
        digest = sha(self.data)
        check(digest == TARGETS[self.abi][3], f"{self.abi}: final SHA-256 mismatch: {digest}")
        return digest


def sysv_hash_section(symbols, nbucket):
    # ELF SysV hash; these two linked tables insert symbols in dynsym order at the bucket head.
    buckets, chain = [0] * nbucket, [0] * len(symbols)
    for i, sym in enumerate(symbols[1:], 1):
        h = 0
        for ch in sym["name"].encode("ascii"):
            h = (h << 4) + ch
            g = h & 0xf0000000
            h = (h ^ (g >> 24)) & ~g
        slot = h % nbucket
        chain[i], buckets[slot] = buckets[slot], i
    return words([nbucket, len(chain)] + buckets + chain)


def emit_tables(img):
    d, layout = img.doc, img.layout
    img.table("<ehdr>", EH.pack(IDENT, 3, d["machine"], 1, int(d["entry"], 0), layout["phoff"],
                                layout["shoff"], layout["flags"], EH.size, PH.size, len(img.ph),
                                SH.size, len(img.sh), list(img.sections).index(".shstrtab")))
    img.table("<phdr>", b"".join(PH.pack(*(p[k] for k in PH_FIELDS)) for p in img.ph))
    img.table("<shdr>", b"".join(SH.pack(*(s[k] for k in SH_FIELDS)) for s in img.sh))
    shstr = bytearray()
    for s in sorted(img.sh, key=lambda s: s["name_offset"]):
        off, name = s["name_offset"], cstr(s["name"])
        if off == len(shstr):
            shstr.extend(name)
        else:  # .plt refers to an existing suffix of .rel.plt
            check(shstr[off:off + len(name)] == name, f"invalid section-name reference {off:#x}")
    img.table(".shstrtab", shstr)

    syms = d["symbol_tables"][".dynsym"]
    by_name = {s["name"]: i for i, s in enumerate(syms)}
    check(len(by_name) == len(syms) and by_name.get("") == 0, "expected unique stable dynsym names")
    strings, records = bytearray(), bytearray()
    for s in syms:
        records.extend(SYM.pack(len(strings), int(s["address"], 0), s["size"],
                                s["binding"] << 4 | s["type"], s["visibility"], s["section_index"]))
        strings.extend(cstr(s["name"]))
    img.table(".dynsym", records)
    dynamic = bytearray()
    for tag, value in layout["dynamic"]:
        if tag in ("NEEDED", "SONAME"):
            off = len(strings)
            strings.extend(cstr(value))
        else:
            off = int(value, 0)
        dynamic.extend(PAIR.pack(DYNAMIC[tag], off))
    img.table(".dynamic", dynamic)
    img.table(".dynstr", strings)
    img.table(".hash", sysv_hash_section(syms, layout["sysv_buckets"]))

    rel = layout["relocations"]
    check(set(rel) == {s["name"] for s in img.sh if s["type"] == 9}, "incomplete SHT_REL inventory")
    for name, rows in rel.items():
        img.table(name, b"".join(PAIR.pack(int(va, 0), by_name[sym] << 8 | REL_TYPES[img.abi][kind])
                                 for va, kind, sym in rows))
    check(set(layout["word_tables"]) == WORD_TABLES.intersection(img.sections), "incomplete word tables")
    for name, values in layout["word_tables"].items():
        img.table(name, words(int(v, 0) for v in values))


ASM_ROW = re.compile(r"([0-9a-fA-F]{8})\t((?:[0-9a-fA-F]{2})+)\t(\S[^\t]*)")


def emit_listings(img, docs):
    suffix, _, _, digest = TARGETS[img.abi]
    root = docs / f"ghidra-{suffix}-final"
    meta = dict(line.split(": ", 1) for line in (root / "metadata.txt").read_text(encoding="utf-8").splitlines()
                if ": " in line)
    check(meta["SHA256"] == digest, f"{root.name}: wrong release")
    base = int(meta["Image base"], 16)
    with (root / "functions.tsv").open(encoding="utf-8", newline="") as f:
        inventory = list(csv.DictReader(f, delimiter="\t"))
    files = {p.stem: p for p in root.glob("*.asm")}
    check(len(files) == len(inventory) and set(files) == {f["address"] for f in inventory},
          f"{root.name}: function inventory / ASM files differ")
    h = hashlib.sha256()
    count = empty = size = 0
    for fn in sorted(inventory, key=lambda f: f["address"]):
        path = files[fn["address"]]
        lines = path.read_text(encoding="utf-8").splitlines()
        check(lines and lines[0] == "; Independent Ghidra disassembly; " + fn["name"],
              f"{path.name}: function name does not match functions.tsv")
        h.update((path.name + "\0" + "\n".join(lines) + "\n\0").encode("utf-8"))
        if len(lines) == 1:
            va = int(fn["address"], 16) - base
            check(not any(p["type"] == 1 and p["vaddr"] <= va < p["vaddr"] + p["memsz"] for p in img.ph),
                  f"{path.name}: empty listing at mapped address")
            empty += 1
        for n, line in enumerate(lines[1:], 2):
            source = f"{path.name}:{n}"
            row = ASM_ROW.fullmatch(line)
            check(row is not None, f"{source}: expected Ghidra VA, hex encoding and mnemonic")
            gh_va, encoding, _mnemonic = row.groups()
            data = bytes.fromhex(encoding)
            off, section = img.map_instruction(int(gh_va, 16) - base, len(data), source)
            img.put(off, data, section, INSN, f"{source} (Ghidra {gh_va})")
            count += 1
            size += len(data)
    return {"base": hex(base), "files": len(files), "empty_unmapped": empty, "instructions": count,
            "instruction_bytes": size, "named_asm_sha256_lf": h.hexdigest()}


def apply_ranges(img, text):
    lines = text.splitlines()
    check(lines and lines[0] == RANGE_HEADER, "unknown ranges schema")
    for n, line in enumerate(lines[1:], 2):
        label = f"{img.abi}.ranges.tsv:{n}"
        name, start, length, encoding, value = line.split("\t")
        off, size = int(start, 0), int(length, 0)
        check(img.region(off, size).name == name, f"{label}: range does not belong to {name}")
        if encoding == "zero" and value == "-":
            data = bytes(size)
        elif encoding == "hex":
            data = bytes.fromhex(value)
        elif encoding == "cstring":
            data = cstr(json.loads(value))
        elif encoding == "le32":
            data = words(int(v, 16) for v in value.split())
        else:
            raise ValueError(f"{label}: unknown range encoding {encoding!r}")
        check(len(data) == size, f"{label}: wrong payload length")
        img.put(off, data, name, RESIDUAL, label)


def report(img, listings, digest):
    def counts(ranges):
        total = sum(r.end - r.start for r in ranges)
        insn, tables, ranges_data = (sum(img.owner.count(k, r.start, r.end) for r in ranges)
                                     for k in (INSN, TABLE, RESIDUAL))
        return {"file_bytes": total, "instruction_bytes": insn, "other_bytes": total - insn,
                "structured_table_bytes": tables, "residual_range_bytes": ranges_data}

    syms = img.doc["symbol_tables"][".dynsym"]
    exports = [s for s in syms if s["section_index"] and s["binding"] in (1, 2) and s["visibility"] in (0, 3)]
    return {
        "abi": img.abi, "sha256": digest, "listings": listings,
        "whole_file": counts(img.regions), "exec_sections": counts([r for r in img.regions if r.executable]),
        "dynsym_entries": len(syms), "dynamic_exports": len(exports),
        "java_exports": sum(s["name"].startswith("Java_") for s in exports),
        "relocation_entries": {k: len(v) for k, v in img.layout["relocations"].items()},
        "regions": [{"name": r.name, "file_start": hex(r.start), "file_end_exclusive": hex(r.end),
                     "section_elf_va": None if r.va is None else hex(r.va), **counts([r])} for r in img.regions],
        "memory_only": [{"name": s["name"], "elf_va": hex(s["address"]), "memory_bytes": s["size"],
                         "file_bytes": 0} for s in img.sh if s["type"] == 8],
    }


def rebuild(abi, docs):
    source = HERE / "sources"
    layout = json.loads((source / f"{abi}.layout.json").read_text(encoding="utf-8"))
    img = Image(abi, load_doc(docs, abi), layout)
    emit_tables(img)
    listings = emit_listings(img, docs)
    check(listings == layout["listings"], f"{abi}: ASM inventory, mnemonic/encoding digest or coverage changed")
    apply_ranges(img, (source / f"{abi}.ranges.tsv").read_text(encoding="utf-8"))
    digest = img.finish()
    return img.data, report(img, listings, digest)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--abi", choices=TARGETS, help="default: both stable ABIs")
    parser.add_argument("--docs", type=Path, default=DOCS, help="directory with portable native analysis")
    args = parser.parse_args()
    # Nothing is published until all selected images have passed the coverage and identity checks.
    results = [rebuild(abi, args.docs) for abi in ([args.abi] if args.abi else TARGETS)]
    for data, info in results:
        out = HERE / "build" / info["abi"]
        out.mkdir(parents=True, exist_ok=True)
        (out / LIB).write_bytes(data)
        (out / "coverage.json").write_bytes((json.dumps(info, indent=2) + "\n").encode("utf-8"))
        f, x = info["whole_file"], info["exec_sections"]
        print(f"{info['abi']}: {info['listings']['instructions']} instructions; file: "
              f"{f['instruction_bytes']} decoded + {f['other_bytes']} other = {len(data)}; "
              f"exec sections: {x['instruction_bytes']} decoded + {x['other_bytes']} other")
        print(f"  {info['sha256']}  {out / LIB}")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError, struct.error) as error:
        raise SystemExit(f"rebuild failed: {error}") from None
