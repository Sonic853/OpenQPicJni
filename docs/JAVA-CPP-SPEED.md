# Java 替代版与 C++ 重建版：Android 同设备速度对照

**目录扫描、EXIF 读取和 GIF 首次播放，C++ 在两种 ABI 上的中位耗时都更短。** ARM64 上有个例外：对已经打开并播放过的 GIF，Java 重播 8 帧少用 22% 时间。4 MiB 文件复制若都计到目标文件 `fsync` 返回，两者接近。

## ARM64 主结果

毫秒，越小越好。单元格是 **P50 / P95**。第一次运行中有两个进程出现明显抖动，所以在同一台 ARM64 模拟器上交换起跑顺序独立复测。下表包含两次的**全部**原始样本，每版每项 64 次；没有挑最快的一轮或剔除慢样本。末列是 Java 与 C++ 的中位耗时之比。

| 操作 | Java | C++ | Java / C++ |
|---|---:|---:|---:|
| GIF 打开并关闭 | 7.91 / 57.35 | 0.25 / 0.62 | 32.01 |
| GIF 新打开并绘制全部 8 帧 | 17.94 / 87.53 | 6.78 / 75.39 | 2.64 |
| GIF 重播全部 8 帧 | 5.35 / 16.87 | 6.84 / 16.50 | 0.78 |
| EXIF 读取 | 1.17 / 2.32 | 0.28 / 0.64 | 4.19 |
| EXIF 改已有方向，计到同步完成 | 24.22 / 117.14 | 1.37 / 4.64 | 17.63 |
| 目录扫描，仅名称 | 59.16 / 179.96 | 0.96 / 3.76 | 61.70 |
| 目录扫描，含文件时间和大小 | 73.62 / 267.93 | 7.49 / 71.02 | 9.83 |
| 复制 4 MiB，计到接口返回 | 70.99 / 237.18 | 57.65 / 276.42 | 1.23 |
| 同一次复制，计到目标文件同步完成 | 70.99 / 237.18 | 68.21 / 309.01 | 1.04 |

- **扫描**：两个实现都交付了相同的 192 个媒体条目。Java 在 `listFiles()` 之后还更新媒体日期索引，逐项查询文件属性并用反射回调；C++ 无该索引，能利用目录项类型按需 `stat`。这里的 9.83 或 61.70 倍是两套现成实现的差别，不能解释成语言本身的差别。
- **GIF**：Java 把解码/合成交给系统 `Movie`。交换顺序前后，新打开并绘制 8 帧的中位数分别是 Java 19.77 / 17.43 ms、C++ 6.98 / 6.51 ms；重播则都是 Java 的中位数较短。重播 P95 两者接近。这里测了全幅、不透明、原尺寸 Bitmap，不代表透明局部帧、缩放或动画 WebP。
- **写文件**：Java 改 EXIF 时创建恢复备份，C++ 修改已有方向标签时不做备份。文件复制虽然产出相同字节，但只有 Java 的 `fuCopyFD` 在返回前主动 `fsync`；补齐同步后两版 ARM64 中位数只差约 2.8 ms，小于波动。不能据此推荐替换复制接口。

原始纳秒值、产物 SHA-256、设备信息和输出校验：[ARM64 第一组](benchmarks/java-cpp-api23/arm64.json) · [交换起跑顺序复测](benchmarks/java-cpp-api23/arm64-repeat.json)。这些是 x86 宿主软件模拟 ARM 的结果；尾延迟较大，**不是 ARM64 真机的帧率、耗电或整款图库的启动时间**。

## ARM32 交叉检查

ARM32（`armeabi` 重建库）的毫秒数，单元格为 **P50 / P95**。仅在同一行横向比较：这是另一台模拟器，绝对时间不适合用来评价 ARM32 与 ARM64 指令集。

| 操作 | Java | C++ |
|---|---:|---:|
| GIF 打开并关闭 | 20.13 / 24.75 | 0.36 / 0.49 |
| GIF 新打开并绘制全部 8 帧 | 22.14 / 29.63 | 14.35 / 16.62 |
| GIF 重播全部 8 帧 | 15.64 / 27.11 | 15.02 / 19.25 |
| EXIF 读取 | 1.10 / 2.10 | 0.29 / 0.46 |
| EXIF 改已有方向，计到同步完成 | 22.02 / 49.72 | 0.71 / 2.24 |
| 目录扫描，仅名称 | 49.83 / 124.74 | 1.20 / 2.44 |
| 目录扫描，含文件时间和大小 | 71.23 / 142.50 | 5.88 / 7.58 |
| 复制 4 MiB，计到接口返回 | 53.83 / 125.81 | 26.84 / 37.04 |
| 同一次复制，计到目标文件同步完成 | 53.83 / 125.81 | 57.48 / 75.61 |

[ARM32 原始纳秒、校验值与构建信息](benchmarks/java-cpp-api23/arm32.json)

## 测的是什么

- Java 取自 [QuickPic-Gallery-Mod-2 `401413b`](https://github.com/jason840709/QuickPic-Gallery-Mod-2/tree/401413b89c3c32aa2b9b86846e642461df9fdd79/src/com/alensw/jni)，含 EXIF、媒体日期索引、动画等真实依赖。C++ 取自 OpenPic 冻结发布目录 `dist/native-recovered/libs`，由 OpenQPicJni `0a2beba` 的恢复源码构建。两边的**实现 DEX 与[体积对照](JAVA-CPP-SIZE.md)逐字节一致**；arm64 用恢复源码编出的 `2db9820d…`，不是旧 APK 的库。
- 两个不带调试标志的 APK 使用相同的测试 DEX、资源、私有 `/data` 存储和软件 `Bitmap`。测试从普通 Android 应用进程用 `System.nanoTime()` 计墙钟时间。在专用 API 23 模拟器上为安装期 dex2oat 指定 `speed`，关闭 CheckJNI；未强制解释执行。
- 宿主为 Intel Core i7-14700F。ARM64 使用 Android Emulator 28.0.23 的 QEMU2（`-accel off`、ranchu），ARM32 使用 classic（goldfish）；均为 API 23、1 个客体 CPU、关闭 GPU，并由探针核对实际进程位数。
- 每个进程先跑 3 轮预热，再记录 8 轮。每组按 `Java/C++/C++/Java`、`C++/Java/Java/C++`（或交换两者）启动，共 8 个独立进程；每组每个实现每项 32 次观测。P50 为中位数，P95 取排序后第 `ceil(0.95 × n)` 项。文件准备、校验哈希、安装和进程启动不计时。这是**热文件缓存、单线程、库调用**测试；首次播放指第一次使用新的 GIF 句柄，不指冷磁盘或应用冷启动。

| 测项 | 单次计时范围与校验 |
|---|---|
| GIF 打开 / 首轮 / 重播 | 同一个 57,719 字节、192×128、8 个不透明全幅帧的 GIF，原尺寸软件 Bitmap。分测从已有 fd 打开并关闭；新句柄分配缓冲、解码绘制 8 帧并释放；复用已播放的句柄和缓冲重播 8 帧。只计处理耗时，不等待每帧的 80 ms 展示延时。计时外核对 8 帧所有像素的 RGBA SHA-256 与生成图像一致。 |
| EXIF 读取 / 改方向 | 551,574 字节、1024×768 的 JPEG，带已有方向标签。读取包含从已打开的 fd 建立 EXIF 句柄、读宽高/方向/ISO、关句柄。写入使用已打开的句柄，在 0° 和 90° 间交替，每次重新打开文件验证；两边都计到目标文件同步完成。Java 另外生成并同步备份，C++ 原地更新已有标签。 |
| 目录扫描 | 256 个文件，192 个匹配图片或视频。扫描到回调结束，分别用标志 `0` 和 `0xf0`（名称；名称加时间/大小）。核对计数、文件名与类型校验和、大小和时间。Java 的媒体日期索引已按生产接口配置；测的是重复扫描同一目录。 |
| 复制 | 4 MiB，源、目标 fd 都从 0 开始，目标初始为空。记录 `fuCopyFD` 的返回时间和到目标文件 `fsync` 的时间；Java 本来就在返回前 `fsync`，C++ 由探针补做。开关 fd、准备目标与 SHA-256 校验不计时。 |

## 复跑

需要 Python 3.9+、Pillow、JDK、Android SDK Build Tools（本次 36.0.0），以及一台 API 23+ 的空闲测试设备。下面路径从 OpenQPicJni 根目录起算。构建产物使用随机的专用测试包名，运行结束会卸载。

```powershell
git clone https://github.com/jason840709/QuickPic-Gallery-Mod-2 $env:TEMP\qpic-java
git -C $env:TEMP\qpic-java checkout 401413b89c3c32aa2b9b86846e642461df9fdd79
$work = "$env:TEMP\qpic-speed-build"  # 构建时应为尚不存在的目录
python native-recovered/tests/perf/bench.py build --work $work `
  --java-src "$env:TEMP\qpic-java\src" --libs "..\OpenPic\dist\native-recovered\libs"
python native-recovered/tests/perf/bench.py run --work $work --serial <adb序列号> --out speed.json
python native-recovered/tests/perf/bench.py run --work $work --serial <同一序列号> --first cpp --out speed-repeat.json
```

[设备端计时与校验](../native-recovered/tests/perf/Bench.java) · [构建、交错运行与统计](../native-recovered/tests/perf/bench.py)
