# GIF JNI：实现依据与自测

`src/gif.cpp` 实现原有 12 个 `gif*` JNI 入口、新增的 `gifGetRepeatCount()` 和 `qpic::initGif()`；`src/gif_codec.hpp` 是它使用的容器、LZW 和合成代码。调用顺序为打开 fd、分配索引缓冲、按帧 decode/draw、分别释放缓冲和图像。每个句柄依次合成到同一张 Java 画布，两个解码缓冲可以交替使用。

## 原库依据

下表是 `analysis/native/ghidra-{arm,x86}-final/` 内 `.c` / `.asm` 的 **Ghidra 地址**（导入基址 `0x10000`）。DEX 名称/描述符另见 `analysis/native/INTERFACES.md`；JNI 映射证据为 `ev_527bb22690ff4a50281c13db07d7bd64018e4435b69b8ca4a5b65e5bce9d8859`。算法判断来自两份静态导出。

| 行为 | ARM | x86 |
|---|---|---|
| 从 fd 的字节 0 读 GIF87a/89a；逻辑宽高、全局表、背景索引；关闭后的资源归属 | `15670`, `158d4` | `173f0`, `17810` |
| 全局/局部表颜色打包；GCE、扩展子块和逐帧索引 | `14df8`, `14e8a`, `14ed4`, `14f66`, `15030` | `16870`, `173f0` |
| 最小码长 1–11，LSB-first 跨子块，Clear、End、前缀/后缀、KwKwK、12 位上限 | `14a80`, `14af4` | `16520`, `165f0` |
| 索引输出上限、短输出透明补值、JNI 返回延时 | `14c90`, `15392` | `179c0` |
| 画布清除条件、透明、交错与采样；Bitmap 字节行距、`int[]` 固定行距 | `14760`, `153e4`, `154b8` | `17b10`, `18050` |
| 动态解析三个 `AndroidBitmap_*` 函数 | `1528c` | `172d0` |

`reference/java/com/alensw/b/h/d.java:38–39,64–90,102–115,127–138` 给出两条画布路径、画布宽高减半和两个独立索引句柄的调用方式。

- 未指定或 0/1 厘秒延时按 100 ms；其他延时乘 10。总时长只累加帧延时。`gifDecodeFrame` 返回延时；短输出有透明索引则用其补齐，否则保留缓冲中原有字节。
- `gifOpenFD(fd,false)` 将 RGB 表项打为 `0xffRRGGBB`；`true` 打为 `0xffBBGGRR`（小端内存即 RGBA）。`gifSetBkColor` 的 32 位值直接送入画布。
- 原库首帧清整张画布，之后只清部分矩形；它没有实现 disposal 3 的快照。当前帧透明处保留画布原值。
- 四遍交错发生在绘制阶段。以逻辑屏原点对齐，从每个完整 `sample × sample` 格取右下角像素；奇数尺寸末端的不完整格舍去。Bitmap 用逻辑宽 / Bitmap 宽求倍率，使用实际字节 stride。

## 有意保留的边界与差异

- 首帧（含循环重启）清整张画布。上一帧 disposal 2 清其裁切矩形，disposal 3 则恢复绘制它之前保存的采样区域。`NETSCAPE2.0` / `ANIMEXTS1.0` 给出额外重复次数；未指定时为零，文件中的零映射为 `-1`（无限）。
- 普通 fd 用 `fstat`、从 0 开始的 `pread` 快照，不改变共享 fd 位置，也不取得调用者 fd 的所有权。非普通、未报告长度的可 seek 描述符用 `lseek` 取长度并恢复。打开后可立即关闭 fd；后续文件修改不反映到快照中，这与原 `MAP_PRIVATE` 映射的可见性可能不同。
- 句柄是公共 `Handles<T>` 的 `jint` ID。索引缓冲初始为零，释放、失效或跨类型的句柄不能访问旧内存。超过 256 MiB 的文件、超过 64 Mi 像素的画布/索引缓冲或超过 262144 帧的输入被拒绝。
- 校验各段/子块边界，仅索引完整帧；后续不能识别或解析的块停止索引，已索引帧仍可用。解码不会跨到下一帧取字节。无有效色表则不绘制，越表颜色不写；容量不足、非正/非二次幂采样、Bitmap 格式或行距不匹配均返回失败。
- `initGif()` 在三个符号齐备时返回 1，否则 0。原 ARM 与 x86 的成功路径返回最后一个 `dlsym` 的地址，加载失败时两 ABI 的返回值也不同；`JniUtils` 静态初始化没有消费这个数值。

## 验证

在 `native-src/` 下，C++ 用例可以独立编译、运行：

```sh
c++ -std=c++17 -O2 tests/gif_codec_test.cpp -o /tmp/gif_codec_test
/tmp/gif_codec_test
```

用例断言码宽增长至 12 位再 Clear、KwKwK、跨子块、两个通道顺序、六帧连续 disposal 状态、局部色表、透明、交错、采样 1/2/4、矩形裁切、画布 padding 及短输出。已用 Windows x64 MSVC `/std:c++17 /W4 /WX /O2` 跑通。此外，JDK ImageIO 把独立的 195×103 索引图编码为 GIF 后，C++ 重建在采样 1/2/4/8 得到的 **26520 个输出像素均与编码前 RGB 一致**。该对照可独立复跑：

```sh
t=$(mktemp -d)
javac --release 11 -d "$t" tests/gif_jvm.java
java -cp "$t" com.alensw.jni.JniUtils --fixture "$t/image.gif" "$t/source.rgb"
/tmp/gif_codec_test "$t/image.gif" "$t/source.rgb"
```

生产文件 `gif.cpp` 已用 Android NDK r16b、API 23、`-std=c++1z -Wall -Wextra -Werror` 分别编译为 ARMv5TE Thumb 和 i686 对象；两者用 `nm` 都能看到 12 个 JNI 函数与 `qpic::initGif()`。

Linux/JDK 11+ 的 `int[]` 自测也可仅链接本模块及公共 JNI 胶水；设置 `JAVA_HOME` 后运行：

```sh
t=$(mktemp -d)
c++ -std=c++17 -O2 -shared -fPIC -pthread \
  -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/linux" \
  src/gif.cpp src/jni.cpp -ldl -o "$t/libgif-test.so"
javac --release 11 -d "$t" tests/gif_jvm.java
java -Xcheck:jni --add-opens java.base/java.io=ALL-UNNAMED \
  -cp "$t" com.alensw.jni.JniUtils "$t/libgif-test.so"
```

该 JNI 用例先验证 fd 偏移、关闭 fd 后仍可解码、两种通道、透明/背景与缓冲复用，再核对 ImageIO 图像的 `int[]`。本次 Windows 本机已编译该 Java 用例并执行其 `--fixture` 路径；Linux/JVM 的 JNI 调用未在本机执行。原 SO / Android Bitmap 的运行差分由全局 `tests/compare_android.py` 与 `NativeProbe.java` 承担。

### arm64 发布库的加载与像素验证

[`android_gif_smoke.cpp`](android_gif_smoke.cpp) 动态链接**实际发布的 SO**，在 fd 关闭后调用其 GIF 解码、绘制等导出，并校验每个像素和数组尾哨兵。它只模拟 `int[]` 的三个 JNI 访问器，不依赖 ART。以下为 POSIX shell 示例：从 `native-src/` 运行，先按上面的 ImageIO 命令生成 `$t/image.gif` 和 `$t/source.rgb`，并用 r28+ 构建 arm64 库。

```sh
bin="$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin"
lib=build/libs/arm64-v8a
"$bin/aarch64-linux-android23-clang++" -std=c++17 -O2 -static-libstdc++ \
  tests/android_gif_smoke.cpp -L"$lib" -lqpicjni156 -o "$t/android_gif_smoke"
adb shell mkdir -p /data/local/tmp/qpic-arm64-smoke
adb push "$t/android_gif_smoke" "$lib/libqpicjni156.so" "$t/image.gif" "$t/source.rgb" /data/local/tmp/qpic-arm64-smoke/
adb shell 'cd /data/local/tmp/qpic-arm64-smoke && chmod 755 android_gif_smoke && LD_LIBRARY_PATH=. ./android_gif_smoke image.gif source.rgb 16384'
```

末尾的 `16384` 要求运行内核确实使用 16 KB 页面；省略它则报告实际页面大小。此次 16 KB AArch64 运行中，两种颜色顺序合计 **53,040** 个像素全部匹配。完整 Android `Bitmap` 和 ART 调用仍使用 `compare_android.py --arm64-port` 对照。
