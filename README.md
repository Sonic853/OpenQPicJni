# libqpicjni156 — standalone library recovery

From this directory:

- Recreate the original 32-bit ELF files: `python native-recovered/exact/rebuild.py`.
- Compile the C++ JNI libraries: `python native-recovered/build_android.py --ndk <NDK-r16b>`.
- Sources, Android comparison instructions and measured results: [native-recovered/README.md](native-recovered/README.md) and [VERIFICATION.md](native-recovered/VERIFICATION.md).

The complete application/Gradle wrapper and published binary downloads are distributed separately.
