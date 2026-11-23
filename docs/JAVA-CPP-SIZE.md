# Java 替代版与 C++ 重建版：同一 OpenPic 底包的大小对照

以稳定版行为为目标，优先 C++；以 APK 体积为目标，本次构建的 **Java 版最小**。这里的 C++ 是从 OpenQPicJni `0a2beba` 编译的库，Java 是 [QuickPic-Gallery-Mod-2 `401413b`](https://github.com/jason840709/QuickPic-Gallery-Mod-2/blob/401413b89c3c32aa2b9b86846e642461df9fdd79/src/com/alensw/jni/JniUtils.java) 的现成替代实现。

## 实测（字节）

| 实现 | 独立 R8 DEX | 随包 `.so` | 库代码合计，未压缩 | 完整签名 APK |
| --- | ---: | ---: | ---: | ---: |
| Java，同一份 DEX 用于各 ABI | 40,148 | 0 | 40,148 | **1,826,121** |
| C++，只含 `arm64-v8a` | 2,596 | 338,056 | 340,652 | **2,157,973** |
| C++，含 `armeabi`、`x86`、`arm64-v8a` | 2,596 | 914,804 | 917,400 | **2,747,941** |

相对 arm64 单 ABI 包，Java APK 少 **331,852 字节（324.1 KiB，15.4%）**；相对三 ABI 合包少 **921,820 字节（900.2 KiB，33.5%）**。独立 DEX 和 `.so` 的大小不等于整包增量：合并 DEX 会共享表项，APK 对 DEX 压缩，未压缩 `.so` 的 ZIP 对齐也占空间。这里没有测量安装后的磁盘占用或应用商店拆包后的下载大小。

## 比较口径

- Java 以生产 `JniUtils.java` 为编译入口，包含 `QuickPicExif`、`MediaDates`、`WebPAnimation` 和所需内部类；没有给依赖放空桩。C++ 使用相同包名的 Java JNI 桥和冻结的 release `.so`。无需引用旧的 arm64 库。
- 两份 Java 入口均使用 `javac --release 8 -g:none`、Android SDK 的 `android.jar`、Build Tools 36.0.0 自带的 R8 8.10.9-dev、`--release --min-api 23`，规则为 `-keep,allowoptimization class com.alensw.jni.** { public *; native <methods>; }`。仅用 D8 release、不做 R8 缩减时，Java 独立 DEX 为 44,712 字节，JNI 桥为 2,560 字节。
- 共用的 OpenPic unsigned APK 输入 SHA-256 为 `e3eeb0672149fa97a8a315f9d6be56c4c03125dfb11b6cf3e955846d6dea8e2a`。从稳定版 Smali 中去掉一份原 `JniUtils` 生成公共 DEX，再用 D8 分别合入两套实现。核对了类集合、`JniUtils` 仍可继承、31 个公开静态方法的完整签名，以及 C++ 桥仍声明这些方法为 native。
- 三包的 255 个非代码原有条目（包括 Manifest 与资源）内容相同。DEX 用 DEFLATE，`.so` 不压缩；均使用 `zipalign -P 16`、同一临时密钥与签名配置，并通过 `apksigner verify` 和 ZIP 对齐检查。此检查不验证 ELF 在 16 KB 设备上是否能加载。

## 选择依据

- **保真**：C++ 对照稳定版，在 [ARM32 与 x86 各 177 项观测](../native-recovered/VERIFICATION.md) 中，已知差异仅为少数写后 JPEG 的方向条目填充字节。它还保留了 Java 替代类没有的两个额外 JNI 导出。
- **体积与维护**：Java 无需随包分发这个库的 ABI 二进制，GIF 使用系统 `Movie`，也不需要为此库维护 NDK 构建。但相同的公开签名不保证行为相同。例如 `fuCopyFD` 在 Java 版会回卷、截断目标并恢复偏移，C++ 版从两个 fd 的当前位置复制；EXIF 写回和扫描计数也有差别。
- **速度**：同一套实现后来在 ARM64、ARM32 Android 模拟器上做了[速度实测](JAVA-CPP-SPEED.md)，分别计时 GIF、EXIF、目录扫描和文件复制。上表只表示体积。
