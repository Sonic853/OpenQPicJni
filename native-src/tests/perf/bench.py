"""Build two release-instrumented APKs and benchmark them on the same Android device."""
import argparse
import hashlib
import io
import json
import math
import os
from pathlib import Path
import random
import re
import shutil
import statistics
import subprocess
import sys
import uuid
import zipfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from fixtures import metadata

COMMIT = "401413b89c3c32aa2b9b86846e642461df9fdd79"
SOURCES = {
    "JniUtils.java": "25104ac9e3df08514c5e8d81f55c20951871690d31debfe4eddea560245a8b65",
    "QuickPicExif.java": "6ed6a036e967d7da6ad04dcfc23f1dc99200ce684537f8dd1ae24abeb1f54cd9",
    "MediaDates.java": "b6a1c925a0facb3482faab9ab91d72998033a511706c372856f889cce0a198fd",
    "WebPAnimation.java": "c352cad9e9064896c74877291fa1a2278877a0000f8dc5e33500059a0e8e1c2b",
}
CASES = ("gif_open_close", "gif_first_8", "gif_replay_8", "exif_read", "exif_edit_synced",
         "scan_names", "scan_stat", "copy_return", "copy_synced")
ROLES = ("jvm", "cpp")


def run(*args, timeout=240):
    p = subprocess.run([str(a) for a in args], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=timeout)
    text = p.stdout.decode("utf-8", errors="replace").strip()
    if p.returncode:
        raise RuntimeError(f"{args[0]} exited {p.returncode}\n{text[-4500:]}")
    return text


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def dump(path, value):
    path.write_text(json.dumps(value, indent=2) + "\n", encoding="utf-8")


def fixtures(folder):
    from PIL import Image, __version__ as pillow
    folder.mkdir()
    w, h = 192, 128
    palette = [255 * ((i >> bit) & 1) for i in range(256) for bit in (0, 1, 2)]
    frames = []
    expected = hashlib.sha256()
    for f in range(8):
        px = bytes((x // 6 + 3 * (y // 5) + f + ((x*y + 17*f) >> 5)) & 7 for y in range(h) for x in range(w))
        frame = Image.frombytes("P", (w, h), px)
        frame.putpalette(palette)
        expected.update(frame.convert("RGBA").tobytes())
        frames.append(frame)
    frames[0].save(folder / "clip.gif", save_all=True, append_images=frames[1:], duration=80,
                   loop=0, disposal=1, optimize=False)
    with Image.open(folder / "clip.gif") as clip:
        assert clip.n_frames == 8
        for n, frame in enumerate(frames):
            clip.seek(n)
            assert clip.convert("RGBA").tobytes() == frame.convert("RGBA").tobytes()

    rgb = random.Random(1979).randbytes(1024 * 768 * 3)
    stream = io.BytesIO()
    Image.frombytes("RGB", (1024, 768), rgb).save(stream, format="JPEG", quality=82)
    jpeg = stream.getvalue()
    (folder / "photo.jpg").write_bytes(jpeg[:2] + metadata("<").replace(b"GT-I8190", b"QPTEST01") + jpeg[2:])
    (folder / "copy.bin").write_bytes(random.Random(5371).randbytes(4 * 1024 * 1024))
    return {"frames_rgba_sha256": expected.hexdigest(), "files": {p.name: sha(p) for p in sorted(folder.iterdir())},
            "bytes": {p.name: p.stat().st_size for p in sorted(folder.iterdir())}, "pillow": pillow}


def build(a):
    w = a.work.resolve()
    w.mkdir(parents=True, exist_ok=False)
    sdk = a.sdk.resolve()
    def version(p):
        return tuple(map(int, re.findall(r"\d+", p.name)))
    platform = max((p for p in (sdk/"platforms").iterdir() if (p/"android.jar").exists()), key=version)
    bt = max((p for p in (sdk/"build-tools").iterdir() if (p/"lib/d8.jar").exists()), key=version)
    android, d8 = platform/"android.jar", bt/"lib/d8.jar"
    java = a.java_src.resolve()/"com/alensw/jni"
    if {name: sha(java/name) for name in SOURCES} != SOURCES:
        raise ValueError(f"Java inputs differ from {COMMIT}")
    prod = HERE.parents[2]/"reference/java/com/alensw/jni/JniUtils.java"
    rules = w/"keep.pro"
    rules.write_text("-keep,allowoptimization class com.alensw.jni.** { public *; native <methods>; }\n")
    common = ["--release", "--min-api", "23", "--lib", android]
    def dex(tool, *args):
        return run("java", "-cp", d8, "com.android.tools.r8."+tool, *args)
    def javac(role, files, *opts):
        out = w/(role+"-classes")
        out.mkdir()
        run("javac", "--release", "8", "-encoding", "UTF-8", "-g:none", "-proc:none", *opts, "-d", out, *files)
        jar = w/(role+".jar")
        run("jar", "cf", jar, "-C", out, ".")
        return jar
    data = {"java_commit": COMMIT, "java_sha256": SOURCES, "bridge_sha256": sha(prod),
            "build_tools": bt.name, "compile_sdk": platform.name, "r8": dex("R8", "--version"),
            "fixtures": fixtures(w/"assets"), "libraries": {}, "apks": {}}
    key = w/"test.p12"
    run("keytool", "-genkeypair", "-noprompt", "-keystore", key, "-storetype", "PKCS12", "-storepass", "qpicperf",
        "-alias", "bench", "-keyalg", "RSA", "-keysize", "2048", "-validity", "30", "-dname", "CN=QPicPerf")
    jars = {"cpp": javac("bridge", [prod], "-cp", android),
            "jvm": javac("impl", [java/name for name in SOURCES], "-cp", android)}
    harness = javac("runner", [HERE/"Bench.java"], "-cp", os.pathsep.join(map(str, (android, jars["cpp"]))))
    dex("D8", *common, "--classpath", jars["cpp"], "--output", w/"runner.zip", harness)
    with zipfile.ZipFile(w/"runner.zip") as z:
        data["common_runner_dex_sha256"] = hashlib.sha256(z.read("classes.dex")).hexdigest()
    libs = sorted(a.libs.glob("*/libqpicjni156.so"))
    if not libs:
        raise ValueError("Expected --libs <directory containing ABI/libqpicjni156.so>")
    for lib in libs:
        data["libraries"][lib.parent.name] = sha(lib)
    prefix = "org.openqpic.bench.b" + uuid.uuid4().hex[:12]
    exe = ".exe" if os.name == "nt" else ""
    for role in ROLES:
        package = prefix+"."+role
        impl = w/(role+"-r8.zip")
        dex("R8", *common, "--pg-conf", rules, "--output", impl, jars[role])
        with zipfile.ZipFile(impl) as z:
            impl_sha = hashlib.sha256(z.read("classes.dex")).hexdigest()
        combined = w/(role+"-merged.zip")
        dex("D8", *common, "--output", combined, w/"runner.zip", impl)
        manifest = w/"AndroidManifest.xml"
        manifest.write_text(f'''<manifest xmlns:android="http://schemas.android.com/apk/res/android"
 package="{package}" android:versionCode="1" android:versionName="1">
 <uses-sdk android:minSdkVersion="23" android:targetSdkVersion="28"/>
 <application android:label="QPicPerf" android:debuggable="false" android:extractNativeLibs="true"/>
 <instrumentation android:name="org.openqpic.bench.Bench" android:targetPackage="{package}"/>
</manifest>''')
        raw, aligned, apk = [w/(role+suffix+".apk") for suffix in ("-raw", "-aligned", "")]
        run(bt/("aapt2"+exe), "link", "-I", android, "--manifest", manifest, "-A", w/"assets", "-o", raw)
        with zipfile.ZipFile(raw, "a", zipfile.ZIP_DEFLATED) as z, zipfile.ZipFile(combined) as merged:
            z.writestr("classes.dex", merged.read("classes.dex"))
            if role == "cpp":
                for lib in libs:
                    z.write(lib, "lib/"+lib.parent.name+"/"+lib.name)
        run(bt/("zipalign"+exe), "-f", "4", raw, aligned)
        signer = ("java", "-jar", bt/"lib/apksigner.jar")
        run(*signer, "sign", "--ks", key, "--ks-pass", "pass:qpicperf", "--v4-signing-enabled", "false",
            "--out", apk, aligned)
        run(*signer, "verify", apk)
        data["apks"][role] = {"package": package, "sha256": sha(apk), "implementation_dex_sha256": impl_sha}
    dump(w/"build.json", data)
    print("Built both release APKs in", w)


def summary(records):
    table = {}
    for case in CASES:
        row = {}
        for role in ROLES:
            arr = sorted(v/1e6 for r in records if r["role"] == role for v in r["samples_ns"][case])
            row[role] = {"n": len(arr), "p50_ms": statistics.median(arr), "p95_ms": arr[math.ceil(.95*len(arr))-1]}
        row["java_over_cpp"] = row["jvm"]["p50_ms"] / row["cpp"]["p50_ms"]
        table[case] = row
    return table


def measure(a):
    if a.blocks <= 0 or a.warm <= 0 or a.reps <= 0:
        raise ValueError("blocks, warm and reps must be positive")
    if a.out.exists():
        raise FileExistsError(a.out)
    a.out.parent.mkdir(exist_ok=True, parents=True)
    adb = shutil.which("adb") or str(a.sdk/"platform-tools"/("adb.exe" if os.name == "nt" else "adb"))
    def device(*cmd, timeout=240):
        return run(adb, "-s", a.serial, *cmd, timeout=timeout)
    def prop(n):
        return device("shell", "getprop", n)
    data = json.loads((a.work/"build.json").read_text("utf-8"))
    api = int(prop("ro.build.version.sdk"))
    abis = prop("ro.product.cpu.abilist").split(",")
    selected = next(abi for abi in abis if abi in data["libraries"])
    bits = 64 if "64" in selected else 32
    first, second = (("jvm", "cpp") if a.first == "jvm" else ("cpp", "jvm"))
    order = [role for block in range(a.blocks)
             for role in ((first, second, second, first) if block % 2 == 0 else (second, first, first, second))]
    result = {"build": data, "device": {"fingerprint": prop("ro.build.fingerprint"), "abi_list": abis,
              "selected_so_abi": selected, "qemu": prop("ro.kernel.qemu"), "model": prop("ro.product.model"),
              "api": api, "hardware": prop("ro.hardware"), "online_cpus": device("shell", "cat", "/sys/devices/system/cpu/online"),
              "dex2oat_filter_prop": prop("dalvik.vm.dex2oat-filter"), "checkjni_prop": prop("dalvik.vm.checkjni"),
              "late_checkjni_prop": prop("debug.checkjni"), "kernel_checkjni_prop": prop("ro.kernel.android.checkjni")},
              "warmups_per_process": a.warm, "samples_per_process": a.reps, "order": order, "records": []}
    installed = []
    try:
        for role in ROLES:
            spec = data["apks"][role]
            apk, pkg = a.work/(role+".apk"), spec["package"]
            if sha(apk) != spec["sha256"]:
                raise ValueError("APK hash changed")
            if "package:"+pkg in device("shell", "pm", "list", "packages", pkg).splitlines():
                raise ValueError("Benchmark package already installed: "+pkg)
            msg = device("install", apk)
            if "Success" not in msg:
                raise RuntimeError(msg)
            installed.append(pkg)
            if api >= 24:
                msg = device("shell", "cmd", "package", "compile", "-f", "-m", "speed", pkg)
                if "Success" not in msg:
                    raise RuntimeError(msg)
        for i, role in enumerate(order):
            pkg = data["apks"][role]["package"]
            device("shell", "am", "force-stop", pkg)
            text = device("shell", "am", "instrument", "-w", "-r", "-e", "warm", str(a.warm), "-e", "reps",
                          str(a.reps), pkg+"/org.openqpic.bench.Bench", timeout=360)
            match = re.search(r"^INSTRUMENTATION_RESULT: qpic=(\{[^\r\n]+\})", text, re.M)
            if not match or "INSTRUMENTATION_CODE: -1" not in text:
                raise RuntimeError(text[-4500:])
            rec = json.loads(match[1])
            ok = rec["checks"]
            if not (rec["bits"] == bits and rec["java"] == (role == "jvm")
                    and rec["build"] == result["device"]["fingerprint"]
                    and ok["frames_rgba_sha256"] == data["fixtures"]["frames_rgba_sha256"]
                    and ok["copy_sha256"] == data["fixtures"]["files"]["copy.bin"]
                    and ok["copy_bytes"] == 4194304 and ok["scan_matches"] == 192
                    and set(rec["samples_ns"]) == set(CASES) and all(
                        len(v) == a.reps and min(v) > 0 for v in rec["samples_ns"].values())):
                raise RuntimeError(f"Result/ABI validation failed: {role}, {rec['bits']} bits, {ok}")
            result["records"].append({"role": role, **rec})
            print(f"{i+1}/{len(order)} {role} ({bits} bit): checked {len(CASES)} series", flush=True)
    finally:
        for pkg in reversed(installed):
            device("uninstall", pkg)
    result["summary"] = summary(result["records"])
    dump(a.out, result)
    for case, row in result["summary"].items():
        print(f"{case:18} java {row['jvm']['p50_ms']:8.3f} ms; cpp {row['cpp']['p50_ms']:8.3f} ms")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="cmd", required=True)
    b = sub.add_parser("build")
    b.add_argument("--java-src", required=True, type=Path, help="QuickPic-Gallery-Mod-2 src/ (pinned commit)")
    b.add_argument("--libs", required=True, type=Path, help="directory of release ABI/libqpicjni156.so")
    r = sub.add_parser("run")
    for subparser in (b, r):
        subparser.add_argument("--sdk", type=Path, default=os.environ.get("ANDROID_HOME") or os.environ.get("ANDROID_SDK_ROOT"))
        subparser.add_argument("--work", required=True, type=Path)
    r.add_argument("--serial", required=True)
    r.add_argument("--out", type=Path, required=True)
    r.add_argument("--blocks", type=int, default=2, help="alternating ABBA/BAAB blocks")
    r.add_argument("--first", choices=ROLES, default="jvm")
    r.add_argument("--warm", type=int, default=3)
    r.add_argument("--reps", type=int, default=8)
    args = parser.parse_args()
    (build if args.cmd == "build" else measure)(args)
