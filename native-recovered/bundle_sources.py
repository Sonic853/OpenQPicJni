"""Make a standalone library source kit; no APK, prebuilt ELF or host toolchain."""
from pathlib import Path
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED


HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
NATIVE = ROOT/"docs/analysis/native"


def main():
    files = {ROOT/"app/src/main/smali/com/alensw/jni/JniUtils.smali",
             ROOT/"reference/java/com/alensw/jni/JniUtils.java",
             ROOT/"docs/PUBLIC-SOURCES-AND-ARM64.md"}
    suffixes = {".md", ".py", ".cpp", ".hpp", ".java", ".mk", ".map", ".json", ".tsv"}
    for p in HERE.rglob("*"):
        if {"build", "__pycache__"}.intersection(p.relative_to(HERE).parts):
            continue
        if p.is_file() and (p.suffix in suffixes or p.name == "CMakeLists.txt"):
            files.add(p)
    for sub in ("ghidra-arm-final", "ghidra-x86-final"):
        files.update(p for p in (NATIVE/sub).iterdir() if p.suffix in {".asm", ".c", ".tsv", ".txt"})
    for name in ("elf-x86.json", "elf-armeabi.json", "interfaces.tsv", "exports-x86.tsv",
                 "exports-armeabi.tsv", "INTERFACES.md", "EXPORTS.md", "REPORT.md"):
        files.add(NATIVE/name)
    out = HERE / "build/qpicjni156-sources.zip"
    out.parent.mkdir(parents=True, exist_ok=True)
    with ZipFile(out.with_suffix(".tmp"), "w") as bundle:
        start = ZipInfo("README.md", (1980, 1, 1, 0, 0, 0))
        start.create_system, start.external_attr = 3, 0o100644 << 16
        bundle.writestr(start, (
            "# libqpicjni156 — standalone library recovery\n\n"
            "From this directory:\n\n"
            "- Recreate the original 32-bit ELF files: `python native-recovered/exact/rebuild.py`.\n"
            "- Compile the original 32-bit ABIs: `python native-recovered/build_android.py --ndk <NDK-r16b>`.\n"
            "- Build the optimized arm64 port: `python native-recovered/build_android.py --abis arm64-v8a --ndk <NDK-r28+>`.\n"
            "- Sources, Android comparison instructions and measured results: "
            "[native-recovered/README.md](native-recovered/README.md) and "
            "[VERIFICATION.md](native-recovered/VERIFICATION.md).\n\n"
            "The complete application/Gradle wrapper and published binary downloads are distributed separately.\n"
        ).encode("utf-8"), compress_type=ZIP_DEFLATED)
        for path in sorted(files):
            info = ZipInfo(path.relative_to(ROOT).as_posix(), (1980, 1, 1, 0, 0, 0))
            info.create_system, info.external_attr = 3, 0o100644 << 16
            bundle.writestr(info, path.read_bytes(), compress_type=ZIP_DEFLATED)
    out.with_suffix(".tmp").replace(out)
    print(f"{out}: {len(files) + 1} source/evidence entries, {out.stat().st_size} bytes")


if __name__ == "__main__":
    main()
