# libqpicjni156 源码恢复

基准是 `OpenPic_stable.apk` 中的 `armeabi`（ARMv5TE）和 `x86`（i686）。两份原库各有 34 个 `Java_com_alensw_jni_JniUtils_*` 导出；32 个有 DEX 声明，`fuCopyFile`、`fuSocketPair` 的签名由机器码推断，并在测试类中调用。

| 需要什么 | 入口 |
| --- | --- |
| 修改算法、从源码编译 JNI 库 | [`src/`](src/)、[`build_android.py`](build_android.py) |
| 连原始私有符号、运行库和 ELF 布局一起逐字节还原 | [`exact/`](exact/README.md) |
| 查看原库和重建库实际处理同一批媒体的结果 | [恢复与验证记录](VERIFICATION.md) |
| 逐个查 JNI 描述符、原地址、汇编和伪代码 | [接口表](../docs/analysis/native/INTERFACES.md) · [动态导出](../docs/analysis/native/EXPORTS.md) |

## 编译、使用

从独立仓库根目录运行。arm64 推荐 NDK r28+；原 `armeabi` 需要最后支持 ARMv5 的 r16b。

```powershell
$arm64 = "$env:ANDROID_HOME\ndk\28.2.13676358"
python native-src/build_android.py --abis arm64-v8a --ndk "$arm64"

# 同时生成三个 ABI；按实际安装位置设置两个 NDK 目录
$legacy = "$env:ANDROID_HOME\ndk\16.1.4479499"
python native-src/build_android.py --abis armeabi x86 arm64-v8a --ndk "$legacy" --arm64-ndk "$arm64"
```

产物位于 `native-src/build/libs/<ABI>/libqpicjni156.so`。脚本核对 ELF 位数、机器类型及 39 个 `Java_*` 函数（原有 34 个接口加 GIF 循环次数和 4 个 APNG 接口）；arm64 还检查每个 `PT_LOAD` 的 16 KB 对齐及 `GNU_RELRO` 和可写数据的分界。`build/build-manifest.json` 按 ABI 记录 NDK 版本、SHA-256、导出名及 arm64 页面布局。三个 ABI 的目标均为 API 23，静态链接 libc++。`CMakeLists.txt` 的 Android arm64 构建使用相同的页面参数。

### 打包调试 APK

独立仓库只提供库源码。若有完整应用的 unsigned APK、调试签名和 Build Tools 35.0.0+，用上一步的三个 ABI 产物执行：

```powershell
python native-src/package_apk.py --include-arm64 `
  --unsigned 'C:\path\to\OpenPic-unsigned.apk' --keystore 'C:\path\to\debug.keystore' `
  --libs native-src/build/libs --build-tools "$env:ANDROID_HOME\build-tools\36.0.0" `
  --java "$env:JAVA_HOME\bin\java.exe" --out native-src/build/apk/OpenPic-recovered-arm64-debug.apk
```

`--include-arm64` 加入或替换未压缩的 `lib/arm64-v8a/libqpicjni156.so`，在签名前做 ZIP 对齐，签名后运行 `apksigner verify`、`zipalign -c -P 16 4` 并逐项核对内容。单独编译 arm64 不会改变 APK。默认打包方式和完整应用的 `:app:assembleRecoveredDebug` 仍只替换 `armeabi`、`x86`；常规 `assembleDebug` 用于原 SO 保真包。

## 源码对应关系

| 模块 | 实现 |
| --- | --- |
| [`src/jni.cpp`](src/jni.cpp)、[`qpic_jni.hpp`](src/qpic_jni.hpp) | 初始化装箱构造器、`File.getPath()`、带斜杠的存储根和 Bitmap 桥。保留 DEX 的 `int` 句柄；可移植实现用不复用的正数 ID，不把 64 位地址截断成 `int`。 |
| [`src/exif.cpp`](src/exif.cpp) | JPEG SOF/APP1、多端序 TIFF、四个 IFD、GPS/标量、缩略图、XMP、机型兼容、方向更新、APP1 重建、FD 扩容搬移及跨句柄保存。见 [EXIF 样例与地址](tests/exif_cases.md)。 |
| [`src/scanner.cpp`](src/scanner.cpp)、[`files.cpp`](src/files.cpp) | 单层扫描、扩展名表、反射回调、隐藏项、元数据与取消、`.nomedia` 祖先查找、文件统计、FD/路径复制、本地 socketpair。见[双 ABI 边界表](tests/scanner_files_contract.md)。 |
| [`src/gif.cpp`](src/gif.cpp)、[`gif_codec.hpp`](src/gif_codec.hpp) | GIF 帧索引、LZW 解码和合成。按目标行计算地址，全局调色板每图展开一次；无透明色的完整 256 色表在原尺寸下直接查表。见 [GIF 契约与像素测试](tests/gif_contract.md)。 |
| [`src/apng.cpp`](src/apng.cpp) | 根据 `acTL`、`fcTL` 和 `fdAT` 索引 APNG。按需从自有的只读文件描述符读取并校验一帧，用系统 zlib 计算 CRC，重组为普通 PNG 交给快图的系统 PNG 解码和合成路径。 |

可维护实现面向 Java/JNI 调用方；私有 C++ 类布局、未在 JNI 中使用的 helper、工具链符号和原 ELF 的字节身份以 `exact/` 为准。原作者注释、私有变量名和构建历史不能从已经 strip 的 ELF 推导出来。

## 复跑对照

使用能运行对应原 ABI 的测试设备或模拟器。探针通过 ART 在两个独立进程中分别加载原库和候选库；自动生成 JPEG/GIF、构造小目录并在运行后删除测试目录，无需安装应用。需要 JDK、Android SDK 的 `android.jar` / build-tools (`d8.jar`) / ADB 和 Python 3.10+：

```powershell
python native-src/exact/rebuild.py --abi x86
python native-src/tests/compare_android.py --serial emulator-5554 `
  --reference native-src/exact/build/x86/libqpicjni156.so `
  --candidate native-src/build/libs/x86/libqpicjni156.so `
  --out build/qpic-runtime-x86.json
```

`--serial` 应替换成自己的设备序列号。`tests/fixtures.py` 自包含，无需 Pillow。Java 声明来自 `reference/java/com/alensw/jni/JniUtils.java`；每次运行记录样本 SHA、设备指纹、两份 ELF SHA 和逐项输出。GIF 处置方法 3 的像素结果会与原库不同，参见 [GIF 像素测试](tests/gif_contract.md)。`python -m unittest discover -s native-src -p "test_*.py"` 运行 Python 规格与 ELF 布局回归用例。

如需验证新 arm64 移植版，可用 `--arm64-port --reference-serial <ARM32设备> --serial <ARM64设备>`，分别指定 `--reference` 为稳定版 `armeabi` 原库、`--candidate` 为源码编译的 `arm64-v8a` 库。
