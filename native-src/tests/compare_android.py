"""Compare actual JNI results on one explicitly selected Android device (no APK install)."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import uuid

from fixtures import write_fixtures


HERE = Path(__file__).resolve().parent
PROJECT = HERE.parents[1]
REFERENCE = PROJECT / "reference/java/com/alensw/jni/JniUtils.java"
PROBE = HERE / "NativeProbe.java"


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def run(argv, timeout=150):
    proc = subprocess.run([str(a) for a in argv], capture_output=True, timeout=timeout)
    out = (proc.stdout + proc.stderr).decode("utf-8", errors="replace").strip()
    if proc.returncode:
        raise RuntimeError(f"{argv[0]} exited {proc.returncode}\n{out[-4000:]}")
    return out


def version(path):
    return tuple(map(int, re.findall(r"\d+", path.parent.parent.name if path.name == "d8.jar" else path.parent.name)))


def probe_jar(sdk, tmp):
    # Derive the 32 public signatures from the recovered Java view of the DEX.
    # The extra two symbols only exist in the ELF; their signatures are inferred.
    methods = re.findall(r"(?:private|public) static native ([^;]+;)", REFERENCE.read_text("utf-8"))
    if len(methods) != 32:
        raise ValueError("JNI declaration inventory changed")
    bridge = tmp / "JniUtils.java"
    bridge.write_text("package com.alensw.jni;\nimport android.graphics.Bitmap;\n"
                      "import java.lang.reflect.Method;\npublic class JniUtils {\n"
                      + "\n".join("public static native " + m for m in methods)
                      + "\npublic static native boolean fuSocketPair(int[] output);"
                      + "\npublic static native boolean fuCopyFile(String a, String b);\n}\n", "utf-8")
    android = max((sdk/"platforms").glob("*/android.jar"), key=version)
    d8 = max((sdk/"build-tools").glob("*/lib/d8.jar"), key=version)
    classes = tmp / "classes"
    classes.mkdir()
    run(["javac", "--release", "8", "-cp", android, "-d", classes, bridge, PROBE])
    dex = tmp / "probe.jar"
    run(["java", "-cp", d8, "com.android.tools.r8.D8", "--min-api", "23", "--lib", android,
         "--output", dex, *sorted(classes.rglob("*.class"))])
    return dex


def observe(adb, jar, fixtures, role, lib, app):
    def shell(cmd):
        return run([*adb, "shell", cmd])
    remote = "/data/local/tmp/qpic-probe-" + uuid.uuid4().hex
    shell("mkdir " + remote)
    try:
        path = remote + "/" + role + ".so"
        run([*adb, "push", jar, remote + "/probe.jar"])
        run([*adb, "push", fixtures, remote + "/fixtures"])
        run([*adb, "push", lib, path])
        shell("chmod 444 " + remote + "/probe.jar")
        text = shell(f"CLASSPATH={remote}/probe.jar {app} -Xint /system/bin "
                     f"com.alensw.jni.NativeProbe {path} {remote}/fixtures {remote}/work")
        values = {}
        end = None
        for line in text.splitlines():
            if line.startswith("QPIC\t"):
                _, k, v = line.split("\t", 2)
                if k in values:
                    raise ValueError("duplicate result key: " + k)
                values[k] = v
            elif line.startswith("QPIC-END\t"):
                end = int(line.split("\t")[1])
        if not values or end != len(values):
            raise RuntimeError(f"{role}: incomplete run ({len(values)} rows)\n{text[-2400:]}")
        return {"sha256": sha(lib), "device": shell("getprop ro.build.fingerprint"),
                "abis": shell("getprop ro.product.cpu.abilist"), "runtime": app + " -Xint", "values": values}
    finally:
        shell("rm -rf " + remote)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--serial", required=True, help="adb serial of a disposable test device")
    p.add_argument("--reference", type=Path, required=True, help="extracted original .so for this ABI")
    p.add_argument("--candidate", type=Path, help="omit for an original-only observation")
    p.add_argument("--arm64-port", action="store_true",
                   help="compare an armeabi original with a source-built AArch64 port")
    p.add_argument("--reference-serial", help="separate original device for a cross-ABI port comparison")
    p.add_argument("--sdk", type=Path, default=os.getenv("ANDROID_HOME") or os.getenv("ANDROID_SDK_ROOT"))
    p.add_argument("--out", type=Path, required=True)
    args = p.parse_args()
    if args.sdk is None:
        p.error("supply --sdk or ANDROID_HOME")
    adb = shutil.which("adb") or args.sdk/"platform-tools"/("adb.exe" if os.name == "nt" else "adb")
    if args.reference_serial and not args.arm64_port:
        p.error("--reference-serial is for the cross-ABI port check; compare like ABIs on the same device")
    # Select the process bitness from the actual ELF header, not from the device's primary ABI.
    elf = args.reference.read_bytes()
    if elf[:5] not in (b"\x7fELF\1", b"\x7fELF\2"):
        p.error("the reference must be an ELF")
    runtime = {"reference": "app_process32" if elf[4] == 1 else "app_process64"}
    if args.candidate:
        c = args.candidate.read_bytes()
        if args.arm64_port:
            if not (elf[:6] == b"\x7fELF\x01\x01" and elf[18:20] == b"\x28\0"
                    and c[:6] == b"\x7fELF\x02\x01" and c[18:20] == b"\xb7\0"):
                p.error("--arm64-port requires an ARM32 reference and an AArch64 candidate")
        elif c[:6] != elf[:6] or c[18:20] != elf[18:20]:
            p.error("candidate ELF class, machine or byte order differs from reference")
        runtime["candidate"] = "app_process32" if c[4] == 1 else "app_process64"
    elif args.arm64_port:
        p.error("--arm64-port requires --candidate")
    observations = {}
    with tempfile.TemporaryDirectory() as temp:
        tmp = Path(temp)
        jar = probe_jar(args.sdk, tmp)
        fixture_dir = tmp/"fixtures"
        write_fixtures(fixture_dir)
        for role, lib in (("reference", args.reference), ("candidate", args.candidate)):
            if lib is None:
                continue
            serial = args.reference_serial if role == "reference" and args.reference_serial else args.serial
            observations[role] = observe([adb, "-s", serial], jar, fixture_dir, role, lib, runtime[role])
        result = {"probe_source_sha256": sha(PROBE),
                  "fixtures": {f.name: sha(f) for f in sorted(fixture_dir.iterdir())},
                  **observations}
    diffs = {}
    if args.candidate:
        a, b = [observations[k]["values"] for k in ("reference", "candidate")]
        diffs = {k: [a.get(k), b.get(k)] for k in sorted(a.keys() | b.keys()) if a.get(k) != b.get(k)}
        # Keep the original raw hashes. Classify a difference as padding-only *only*
        # when the whole-file digests match after normalizing exactly two TIFF bytes.
        padding = {}
        for name in ("plain", "little", "big", "no-tag", "save"):
            raw, normalized = name + ".bytes", name + ".defined-bytes"
            if raw in diffs and normalized in a and a[normalized] == b.get(normalized):
                padding[raw] = diffs.pop(raw)
        result["orientation_padding_only"] = padding
        result["other_differences"] = diffs
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(result, indent=2, ensure_ascii=False) + "\n", "utf-8")
    print(f"{len(observations['reference']['values'])} reference observations; "
          + (f"{len(result['orientation_padding_only'])} padding-only, {len(diffs)} other differences"
             if args.candidate else "original only") + f": {args.out}")
    if diffs:
        print("different keys:", ", ".join(diffs))
        raise SystemExit(1)


if __name__ == "__main__":
    main()
