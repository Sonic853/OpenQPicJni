"""Package the recovered libraries in a separate, debug-signed APK."""
import argparse
import copy
from hashlib import sha256
from pathlib import Path
import shutil
import subprocess
import tempfile
import zipfile

from elf_layout import arm64_page_layout


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for name in ("unsigned", "libs", "build-tools", "keystore", "out", "java"):
        p.add_argument("--" + name, type=Path, required=True)
    p.add_argument("--include-arm64", action="store_true",
                   help="add/replace the source-built arm64-v8a library (Build Tools 35+)")
    args = p.parse_args()
    soname = "libqpicjni156.so"
    libs = {f"lib/{abi}/{soname}": (args.libs/abi/soname).read_bytes() for abi in ("armeabi", "x86")}
    required = set(libs)
    arm64 = f"lib/arm64-v8a/{soname}"
    if args.include_arm64:
        libs[arm64] = (args.libs/"arm64-v8a"/soname).read_bytes()
        arm64_page_layout(libs[arm64])
    align_flags = ["-P", "16"] if args.include_arm64 else ["-p"]
    args.out.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=args.out.parent) as tmp:
        base = Path(tmp)
        replaced, aligned, signed = (base/n for n in ("replaced.apk", "aligned.apk", "signed.apk"))
        with zipfile.ZipFile(args.unsigned) as src, zipfile.ZipFile(replaced, "w") as dst:
            if not required <= set(src.namelist()):
                raise ValueError("unsigned APK is missing the expected native libraries")
            if len(src.namelist()) != len(set(src.namelist())):
                raise ValueError("duplicate entries in unsigned APK")
            for entry in src.infolist():
                if entry.filename in libs:
                    info = copy.copy(entry)
                    if info.filename == arm64:
                        info.compress_type = zipfile.ZIP_STORED
                    dst.writestr(info, libs[info.filename])
                else:
                    # zipfile updates the destination's ZipInfo; keep the reader's metadata intact.
                    with src.open(entry) as a, dst.open(copy.copy(entry), "w") as b:
                        shutil.copyfileobj(a, b)
            if args.include_arm64 and arm64 not in src.namelist():
                dst.writestr(zipfile.ZipInfo(arm64), libs[arm64], compress_type=zipfile.ZIP_STORED)
        zipalign = args.build_tools / ("zipalign.exe" if (args.build_tools/"zipalign.exe").exists() else "zipalign")
        signer = [str(args.java), "-jar", str(args.build_tools/"lib/apksigner.jar")]
        subprocess.run([str(zipalign), "-f", *align_flags, "4", str(replaced), str(aligned)], check=True)
        subprocess.run([*signer, "sign", "--ks", str(args.keystore), "--ks-key-alias", "androiddebugkey",
                        "--ks-pass", "pass:android", "--key-pass", "pass:android",
                        "--out", str(signed), str(aligned)], check=True)
        subprocess.run([*signer, "verify", str(signed)], check=True)
        subprocess.run([str(zipalign), "-c", *align_flags, "4", str(signed)], check=True)
        with zipfile.ZipFile(args.unsigned) as before, zipfile.ZipFile(signed) as after:
            expected_names = set(before.namelist()) | libs.keys()
            for name in expected_names:
                expected = libs[name] if name in libs else before.read(name)
                if after.read(name) != expected:
                    raise ValueError(f"packaging changed entry: {name}")
            new_entries = set(after.namelist()) - expected_names
            if any(not n.startswith("META-INF/") for n in new_entries):
                raise ValueError("unexpected additional APK entries: " + repr(new_entries))
        signed.replace(args.out)
    print(f"{args.out}: SHA-256 {sha256(args.out.read_bytes()).hexdigest()} ({len(libs)} source-built libraries)")


if __name__ == "__main__":
    main()
