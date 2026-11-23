# libqpicjni156 — standalone library recovery

From this directory:

- Recreate the original 32-bit ELF files: `python native-recovered/exact/rebuild.py`.
- Compile the original 32-bit ABIs: `python native-recovered/build_android.py --ndk <NDK-r16b>`.
- Build the optimized arm64 port: `python native-recovered/build_android.py --abis arm64-v8a --ndk <NDK-r28+>`. The verified library is `native-recovered/build/libs/arm64-v8a/libqpicjni156.so`.
- Sources, Android comparison instructions and measured results: [native-recovered/README.md](native-recovered/README.md) and [VERIFICATION.md](native-recovered/VERIFICATION.md).
- [公开实现对照与 arm64-v8a 优化分析](docs/PUBLIC-SOURCES-AND-ARM64.md) — the baseline experiments; [arm64 优化验证](native-recovered/VERIFICATION.md#arm64-优化验证) records the implemented changes.

The complete application/Gradle wrapper and published binary downloads are distributed separately.
