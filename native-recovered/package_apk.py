"""Package the two recovered 32-bit libraries in a separate, debug-signed APK."""
import argparse
import copy
from hashlib import sha256
from pathlib import Path
import shutil
import subprocess
import tempfile
import zipfile


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for name in ("unsigned", "libs", "build-tools", "keystore", "out", "java"):
        p.add_argument("--" + name, type=Path, required=True)
    args = p.parse_args()
    libs = {f"lib/{abi}/libqpicjni156.so": args.libs/abi/"libqpicjni156.so" for abi in ("armeabi", "x86")}
    args.out.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=args.out.parent) as tmp:
        base = Path(tmp)
        replaced, aligned, signed = (base/n for n in ("replaced.apk", "aligned.apk", "signed.apk"))
        with zipfile.ZipFile(args.unsigned) as src, zipfile.ZipFile(replaced, "w") as dst:
            if not libs.keys() <= set(src.namelist()):
                raise ValueError("unsigned APK is missing the expected native libraries")
            if len(src.namelist()) != len(set(src.namelist())):
                raise ValueError("duplicate entries in unsigned APK")
            for entry in src.infolist():
                if entry.filename in libs:
                    dst.writestr(entry, libs[entry.filename].read_bytes())
                else:
                    # zipfile updates the destination's ZipInfo; keep the reader's metadata intact.
                    with src.open(entry) as a, dst.open(copy.copy(entry), "w") as b:
                        shutil.copyfileobj(a, b)
        zipalign = args.build_tools / ("zipalign.exe" if (args.build_tools/"zipalign.exe").exists() else "zipalign")
        signer = [str(args.java), "-jar", str(args.build_tools/"lib/apksigner.jar")]
        subprocess.run([str(zipalign), "-f", "-p", "4", str(replaced), str(aligned)], check=True)
        subprocess.run([*signer, "sign", "--ks", str(args.keystore), "--ks-key-alias", "androiddebugkey",
                        "--ks-pass", "pass:android", "--key-pass", "pass:android",
                        "--out", str(signed), str(aligned)], check=True)
        subprocess.run([*signer, "verify", str(signed)], check=True)
        subprocess.run([str(zipalign), "-c", "-p", "4", str(signed)], check=True)
        with zipfile.ZipFile(args.unsigned) as before, zipfile.ZipFile(signed) as after:
            for name in before.namelist():
                expected = libs[name].read_bytes() if name in libs else before.read(name)
                if after.read(name) != expected:
                    raise ValueError(f"packaging changed entry: {name}")
            new_entries = set(after.namelist()) - set(before.namelist())
            if any(not n.startswith("META-INF/") for n in new_entries):
                raise ValueError("unexpected additional APK entries: " + repr(new_entries))
        signed.replace(args.out)
    print(f"{args.out}: SHA-256 {sha256(args.out.read_bytes()).hexdigest()} (two source-built libraries)")


if __name__ == "__main__":
    main()
