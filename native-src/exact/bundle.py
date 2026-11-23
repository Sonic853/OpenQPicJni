"""Make and verify a movable, source-only ZIP from the two stable portable analysis directories."""

import argparse
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo

sys.dont_write_bytecode = True
import rebuild as r

EXACT_DIR = r.HERE.relative_to(r.HERE.parents[1])  # same layout in the repo and the extracted kit


def members(docs):
    native = "docs/analysis/native/"
    for name in ("README.md", "rebuild.py", "capture.py", "bundle.py"):
        yield (EXACT_DIR / name).as_posix(), r.HERE / name
    for abi, (suffix, *_) in r.TARGETS.items():
        for ext in ("layout.json", "ranges.tsv"):
            name = f"sources/{abi}.{ext}"
            yield (EXACT_DIR / name).as_posix(), r.HERE / name
        name = f"elf-{abi}.json"
        yield native + name, docs / name
        gh = f"ghidra-{suffix}-final"
        for name in ("metadata.txt", "functions.tsv", "symbols.tsv"):
            yield native + gh + "/" + name, docs / gh / name
        for path in sorted((docs / gh).glob("*.asm")):
            yield native + gh + "/" + path.name, path


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--docs", type=Path, default=r.DOCS)
    args = parser.parse_args()
    out = r.HERE / "build"
    out.mkdir(exist_ok=True)
    name = "openpic-exact-sources.zip"
    with TemporaryDirectory(dir=out) as tmp:
        tmp = Path(tmp)
        archive, stage = tmp / name, tmp / "standalone"
        with ZipFile(archive, "w") as z:
            for filename, path in sorted(members(args.docs)):
                # Fixed member timestamps/attributes, no host paths or build outputs.
                entry = ZipInfo(filename)
                entry.create_system, entry.external_attr = 3, 0o100644 << 16
                z.writestr(entry, path.read_bytes(), compress_type=ZIP_DEFLATED)
        with ZipFile(archive) as z:
            z.extractall(stage)
        project = stage / EXACT_DIR
        subprocess.run([sys.executable, "-I", "-B", str(project / "rebuild.py")], cwd=stage, check=True)
        for abi, (_, _, _, digest) in r.TARGETS.items():
            r.check(r.sha((project / "build" / abi / r.LIB).read_bytes()) == digest,
                    f"{abi}: packaged source build differs")
        archive.replace(out / name)
    print(f"Verified standalone source archive: {out / name}")


if __name__ == "__main__":
    main()
