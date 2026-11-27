"""Build the reconstructed JNI implementation and verify its public ELF surface."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess

from elf_layout import arm64_page_layout


HERE = Path(__file__).resolve().parent
PREFIX = "Java_com_alensw_jni_JniUtils_"
MACHINES = {"armeabi": (1, 40), "armeabi-v7a": (1, 40), "x86": (1, 3),
            "arm64-v8a": (2, 183), "x86_64": (2, 62)}


def ndk_dir(arg):
    if arg:
        return Path(arg)
    for key in ("ANDROID_NDK_HOME", "ANDROID_NDK_ROOT"):
        if os.getenv(key):
            return Path(os.environ[key])
    local = HERE.parent / ".local/qpic-toolchain/android-ndk-r16b"
    if local.is_dir():
        return local
    sdk = os.getenv("ANDROID_HOME") or os.getenv("ANDROID_SDK_ROOT")
    if sdk:
        return Path(sdk) / "ndk/16.1.4479499"
    raise SystemExit("Supply --ndk DIR (r16b for the original armeabi).")


def expected_methods():
    smali = HERE.parent / "app/src/main/smali/com/alensw/jni/JniUtils.smali"
    declared = re.findall(r"^\.method [^\r\n]*\bnative (\w+)\(", smali.read_text("utf-8"), re.M)
    if len(set(declared)) != 32 or len(declared) != 32:
        raise ValueError(f"unexpected native declarations in {smali}")
    return {PREFIX + n for n in [*declared, "fuCopyFile", "fuSocketPair", "gifGetRepeatCount",
                                 "apngHasAnimation", "apngOpenFD", "apngReadFrame", "apngClose"]}


def exported_jni(elf):
    """Read the little-endian ELF section linkage; do not count names in .strtab or imports."""
    if elf[:4] != b"\x7fELF" or elf[4] not in (1, 2) or elf[5] != 1:
        raise ValueError("unsupported ELF layout")
    wide = elf[4] == 2
    shoff = struct.unpack_from("<Q" if wide else "<I", elf, 40 if wide else 32)[0]
    entsize, count = struct.unpack_from("<HH", elf, 58 if wide else 46)
    sh = [struct.unpack_from("<IIQQQQIIQQ" if wide else "<10I", elf, shoff + i*entsize)
          for i in range(count)]
    names = []
    for section in sh:
        if section[1] != 11:  # SHT_DYNSYM
            continue
        strings = sh[section[6]]
        table = elf[strings[4]:strings[4] + strings[5]]
        for pos in range(section[4], section[4] + section[5], section[9]):
            if wide:
                index, info, other, owner, _, _ = struct.unpack_from("<IBBHQQ", elf, pos)
            else:
                index, _, _, info, other, owner = struct.unpack_from("<IIIBBH", elf, pos)
            if owner and info >> 4 in (1, 2) and info & 15 == 2 and other & 3 in (0, 3):
                name = table[index:table.index(b"\0", index)].decode("ascii")
                if name.startswith("Java_"):
                    names.append(name)
    return names


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--ndk", help="Android NDK directory")
    p.add_argument("--arm64-ndk", type=Path, help="override --ndk for arm64-v8a only (recommended: r28+)")
    p.add_argument("--abis", nargs="+", choices=MACHINES, default=["armeabi", "x86"])
    p.add_argument("--out", type=Path, default=HERE/"build")
    args = p.parse_args()
    if args.arm64_ndk and "arm64-v8a" not in args.abis:
        p.error("--arm64-ndk requires arm64-v8a in --abis")
    out = args.out.resolve()
    stages = {}
    for abi in dict.fromkeys(args.abis):
        ndk = ndk_dir((args.arm64_ndk if abi == "arm64-v8a" else None) or args.ndk).resolve()
        tool = ndk / ("ndk-build.cmd" if os.name == "nt" else "ndk-build")
        if not tool.exists():
            p.error(f"{tool} does not exist; install/select the Android NDK")
        revision = re.search(r"Pkg.Revision\s*=\s*(\S+)", (ndk/"source.properties").read_text()).group(1)
        if abi == "armeabi" and int(revision.split(".")[0]) > 16:
            p.error("armeabi needs NDK r16b; supply the modern toolchain with --arm64-ndk instead")
        # ndk-build cleans sibling ABIs from its staging area. Keep both staging
        # and objects separate by compiler so switching NDKs cannot reuse old objects.
        staging = out / "stage" / revision / abi
        subprocess.run([str(tool), "-j" + str(min(8, os.cpu_count() or 1)),
                        "NDK_PROJECT_PATH=.", "APP_BUILD_SCRIPT=jni/Android.mk",
                        "NDK_APPLICATION_MK=jni/Application.mk",
                        f"NDK_OUT={out / 'obj' / revision / abi}", f"NDK_LIBS_OUT={staging}",
                        "APP_ABI=" + abi], cwd=HERE, check=True)
        stages[abi] = revision, staging / abi / "libqpicjni156.so"
    methods = expected_methods()
    artifacts = {}
    for abi, (revision, staged) in stages.items():
        elf = staged.read_bytes()
        ident = (elf[4], struct.unpack_from("<H", elf, 18)[0])
        names = exported_jni(elf)
        if ident != MACHINES[abi] or len(names) != len(methods) or set(names) != methods:
            raise ValueError(f"{abi}: wrong ELF machine/class or JNI exports: {set(names) ^ methods}")
        layout = arm64_page_layout(elf) if abi == "arm64-v8a" else None
        lib = out / "libs" / abi / staged.name
        lib.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(staged, lib)
        artifacts[abi] = {"path": lib.relative_to(out).as_posix(), "sha256": hashlib.sha256(elf).hexdigest(),
                          "bytes": len(elf), "elf_class": ident[0], "elf_machine": ident[1],
                          "ndk": revision, "origin": "recovered JNI source", "jni_exports": sorted(names)}
        if layout is not None:
            artifacts[abi]["elf_page_layout"] = layout
    revisions = {revision for revision, _ in stages.values()}
    (out/"build-manifest.json").write_text(json.dumps({"ndk": revisions.pop() if len(revisions) == 1 else None,
        "android_api": 23,
        "source_basis": ["armeabi", "x86"], "artifacts": artifacts}, indent=2) + "\n", "utf-8")
    for abi, lib in artifacts.items():
        print(f"{abi}: {lib['bytes']} bytes, {len(methods)} JNI exports, SHA-256 {lib['sha256']}")


if __name__ == "__main__":
    main()
