# EXIF JNI 检查

`exif_cases.java` 是独立探针，只需重建的共享库和一个可写的临时目录。它自带 `com.alensw.jni.JniUtils` 测试声明，应单独编译，不与 APK 的同名类放在一个 classpath。每个写入用例都使用新建的临时 JPEG。

在 POSIX JVM 中：

```sh
javac --release 8 -d "$classes" exif_cases.java
java --add-opens java.base/java.io=ALL-UNNAMED -cp "$classes" \
    com.alensw.jni.exif_cases /absolute/path/to/libqpicjni156.so "$work"
```

在 Android 6 ART 中，可把这些 `.class` 用 D8 `--min-api 23` 打成 dex jar；将 jar、匹配 ABI 的库放入测试目录后，在设备 shell 执行：

```sh
CLASSPATH="$work/exif-cases.jar" app_process32 /system/bin \
    com.alensw.jni.exif_cases "$work/libqpicjni156.so" "$work"
```

成功输出 `EXIF PASS: 148 checks`。用例生成完整的 7×5 灰度 JPEG，按以下可观察结果断言：

- 在无 APP1 和已有紧凑 APP1 中插入方向，搬移超过两个 4096 字节块；验证搬移内容、FD 共享位置和重开角度。
- 已有方向只覆盖一个条目。缺方向的已解析 IFD0 在同一句柄上连续重建会累计条目；新建的临时 IFD0 不会如此。
- II/MM、内联/外置值、首个 ASCII 字符串、GPS、IFD1 高标签回退、按本机字节序读取的 FLOAT 和固定步长的三元组。
- 独立读取重建后的 TIFF 指针，检查未对齐的值区布局、原有内联填充、MakerNote 内容、缩略图保留/舍弃及新 IFD1 的两个条目。
- 首个 EXIF、多 APP1、XMP panorama、`GT-I8190` 前缀与特定 EOI 尾部，以及 `SaveTo` 后源文件、源句柄和目标句柄各自的状态。

## 证据与范围

| 路径 | ARM / x86 Ghidra 地址 |
| --- | --- |
| marker 扫描、EXIF/XMP、Samsung 尾部 | `13600` / `12330`；ARM `13474`、`12c34` |
| IFD 解析、tag 查找与数值 | `13244` / `11780`；ARM `12d50`、`131f4`、`137e0`；x86 `13cb0`、`14120` |
| APP1 布局和内联/外置数据 | `12f08` / `12ad0`；ARM `12c10`、`12df4` |
| 方向更新、跨句柄保存、文件搬移 | `13c1c` / `146a0`；`13ce8` / `14940`；`13860` / `13750`；ARM `1392c` |

`src/exif.cpp` 已用本工程 NDK r16b（`-std=c++1z -Wall -Wextra -Werror`）分别编译为 ARMv5TE Thumb 和 i686 对象。148 个断言在桌面 JVM 上通过；这次本地检查用临时 Windows CRT/JNI 适配器将 Java 文件句柄转换为 `fd`。原始二进制的 ART 观测由整体对照探针提供。

对 `build/qpic-reference-{armeabi,x86}.json` 中探针 SHA `2f5f06628ba506fb06a2c3b4c133f316da153b386702925504bde82448d63075` 的五个 JPEG 输入先核验 SHA，再将桌面重建版的 114 项 EXIF 输出与记录离线对照。109 个非整文件 SHA 的结果全部一致。五个写后文件长度分别为 323、1013、1013、1001、906；ARM 该次记录的 `little.bytes`、`big.bytes` 也逐字节摘要一致。另三个 ARM 整文件摘要、五个 x86 整文件摘要不同。

生成的 Orientation 是一个 `SHORT[1]`。两个原库都写出 12 字节条目，但只初始化前 10 字节（ARM `12d98`、`13c1c`；x86 `146a0`、`12ad0`）。重建版将末两字节固定为零。探针在构造了期望文件的用例里只跳过这两字节，再比较其余全部字节；原始 JSON 中的未归一化 SHA 本身不能证明差异仅限填充。`Rebuild` 只搬运 opaque MakerNote 字节，不重新解释其中的厂商偏移。超过单个 JPEG APP1 可表示容量时拒绝序列化；磁盘满、短写和并发修改同一个文件未做运行对照。
