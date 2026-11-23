# libqpicjni156 源码恢复

基准是 `OpenPic_stable.apk` 中的 `armeabi`（ARMv5TE）和 `x86`（i686）。两份原库各有 34 个 `Java_com_alensw_jni_JniUtils_*` 导出；32 个有 DEX 声明，`fuCopyFile`、`fuSocketPair` 的签名由机器码推断，并在测试类中调用。

| 需要什么 | 入口 |
| --- | --- |
| 修改算法、从源码编译 JNI 库 | [`src/`](src/)、[`build_android.py`](build_android.py) |
| 连原始私有符号、运行库和 ELF 布局一起逐字节还原 | [`exact/`](exact/README.md) |
| 查看原库和重建库实际处理同一批媒体的结果 | [恢复与验证记录](VERIFICATION.md) |
| 逐个查 JNI 描述符、原地址、汇编和伪代码 | [接口表](../docs/analysis/native/INTERFACES.md) · [动态导出](../docs/analysis/native/EXPORTS.md) |

## 编译、使用

在 `OpenPic/`（有 `gradlew.bat` 的目录）执行：

```powershell
# 选定 NDK r16b（16.1.4479499）。它是最后支持原 armeabi 的 NDK。
$env:ANDROID_NDK_HOME = 'C:\Android\Sdk\ndk\16.1.4479499'
.\gradlew.bat --offline assembleRecoveredNative
```

得到 `native-recovered/build/libs/{armeabi,x86}/libqpicjni156.so`。脚本还会检查 ELF 机器类型、位数和**已定义且可见的函数导出**，将 SHA-256 写入 `native-recovered/build/build-manifest.json`。使用静态 libc++，无需额外分发 `libc++_shared.so`。

```powershell
# 同一套 C++ 源码生成 64 位移植产物；不需要 64 位原库
python native-recovered/build_android.py --abis armeabi x86 arm64-v8a

# 生成包含两个重建 32 位 so 的独立调试 APK
.\gradlew.bat --offline :app:assembleRecoveredDebug
```

新包位于 `app/build/outputs/apk/recovered/OpenPic-recovered-debug.apk`。打包器逐项读取签名后的 ZIP，核对两份库来自以上源码构建，其余原有条目内容与 unsigned APK 一致。常规 `assembleDebug` 仍用于生成原 SO 保真包。`CMakeLists.txt` 也支持 Android NDK 工具链或 POSIX/JDK 主机构建。

## 源码对应关系

| 模块 | 实现 |
| --- | --- |
| [`src/jni.cpp`](src/jni.cpp)、[`qpic_jni.hpp`](src/qpic_jni.hpp) | 初始化装箱构造器、`File.getPath()`、带斜杠的存储根和 Bitmap 桥。保留 DEX 的 `int` 句柄；可移植实现用不复用的正数 ID，不把 64 位地址截断成 `int`。 |
| [`src/exif.cpp`](src/exif.cpp) | JPEG SOF/APP1、多端序 TIFF、四个 IFD、GPS/标量、缩略图、XMP、机型兼容、方向更新、APP1 重建、FD 扩容搬移及跨句柄保存。见 [EXIF 样例与地址](tests/exif_cases.md)。 |
| [`src/scanner.cpp`](src/scanner.cpp)、[`files.cpp`](src/files.cpp) | 单层扫描、扩展名表、反射回调、隐藏项、元数据与取消、`.nomedia` 祖先查找、文件统计、FD/路径复制、本地 socketpair。见[双 ABI 边界表](tests/scanner_files_contract.md)。 |
| [`src/gif.cpp`](src/gif.cpp) | GIF87a/89a 帧索引、延时与调色板、LZW 解码、透明/交错/处置、采样，以及在 `Bitmap` 或 `int[]` 上绘制。 |

可维护实现面向 Java/JNI 调用方；私有 C++ 类布局、未在 JNI 中使用的 helper、工具链符号和原 ELF 的字节身份以 `exact/` 为准。原作者注释、私有变量名和构建历史不能从已经 strip 的 ELF 推导出来。

## 复跑对照

使用能运行对应原 ABI 的测试设备或模拟器。探针通过 ART 在两个独立进程中分别加载原库和候选库；自动生成 JPEG/GIF、构造小目录并在运行后删除测试目录，无需安装应用。需要 JDK、Android SDK 的 `android.jar` / build-tools (`d8.jar`) / ADB 和 Python 3.10+：

```powershell
python native-recovered/tests/compare_android.py --serial emulator-5554 `
  --reference app/src/main/lib/x86/libqpicjni156.so `
  --candidate native-recovered/build/libs/x86/libqpicjni156.so `
  --out build/qpic-runtime-x86.json
```

`--serial` 应替换成自己的设备序列号。`tests/fixtures.py` 自包含，无需 Pillow。Java 声明来自 `reference/java/com/alensw/jni/JniUtils.java`；每次运行记录样本 SHA、设备指纹、两份 ELF SHA 和逐项输出。`python -m unittest discover -s native-recovered -p test_recovered.py` 可独立运行原有的 16 个 Python 规格用例。

如需验证新 arm64 移植版，可用 `--arm64-port --reference-serial <ARM32设备> --serial <ARM64设备>`，分别指定 `--reference` 为稳定版 `armeabi` 原库、`--candidate` 为源码编译的 `arm64-v8a` 库。
