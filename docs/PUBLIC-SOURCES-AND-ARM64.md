# 公开实现对照与 arm64-v8a 优化分析

分析基准：`0a2beba241ab152183c62be2604449a524747051`，2026-11-23。下文的 AArch64 库均由本仓库源码交叉编译；没有使用其他 APK 的 arm64 原件。

**结论：有同接口的公开 Java 实现，也有能对应到函数名和状态布局的公开 LZW 内核，但没有查到可直接替换整库的原版 C++ 工程。** 对 arm64，第一步是修正 16 KB 页面的 ELF 布局并验证实际加载；性能上最有证据、改动最小的切入点是 GIF 绘制的逐像素除法。

**实施状态：** 以下实验记录的是上述基准提交。16 KB 链接和打包检查、GIF 按行绘制、全局色表复用、不透明 256 色快路径及 48 字节帧索引现已合入工作树。见[构建命令](../native-recovered/README.md#编译使用)和[优化后实测](../native-recovered/VERIFICATION.md#arm64-优化验证)。

## 1. 哪些公开代码真正对应？

| 公开实现（固定版本） | 与本库的关系 | 能用来做什么 |
| --- | --- | --- |
| [QuickPic-Gallery-Mod-2 / JniUtils.java](https://github.com/jason840709/QuickPic-Gallery-Mod-2/blob/401413b89c3c32aa2b9b86846e642461df9fdd79/src/com/alensw/jni/JniUtils.java)、[QuickPicExif.java](https://github.com/jason840709/QuickPic-Gallery-Mod-2/blob/401413b89c3c32aa2b9b86846e642461df9fdd79/src/com/alensw/jni/QuickPicExif.java) | 最接近的**应用接口替代**。[本库 DEX 声明](../app/src/main/smali/com/alensw/jni/JniUtils.smali)的 32 个 native 方法中，31 个公开方法的名字、参数类型和返回类型全部吻合；剩余的是本库私有的 `init(String):int`。本库两个仅 ELF 导出的 `fuCopyFile`、`fuSocketPair` 也不在该 Java 类中。 | 可借鉴调用方式、测试和纯 Java 移植路线。作者也[说明它是重写而非原生重编](https://github.com/WSTxda/QP-Gallery-Releases/issues/72#issuecomment-6241879744)；[MIT 声明](https://github.com/jason840709/QuickPic-Gallery-Mod-2/blob/401413b89c3c32aa2b9b86846e642461df9fdd79/LICENSING.md)限定于其新增内容。 |
| [FFmpeg n0.8 / `libavcodec/lzw.c`](https://github.com/FFmpeg/FFmpeg/blob/86824c1dcb3eaffc2b143de452e8082dc3c59822/libavcodec/lzw.c#L44-L65) | **高度吻合的历史内核**。原 32 位库导出了 `ff_lzw_decode_init`、`ff_lzw_decode`。不仅都用 LZW：FFmpeg 的 32 位状态布局对应原件的栈 `+0x44`、suffix `+0x1044`、prefix `+0x2044`、子块计数 `+0x4044`，并有相同的 12 位上限与 `extra_slot` 增宽逻辑。[原件初始化](analysis/native/ghidra-x86-final/00016520.c)及[解码](analysis/native/ghidra-x86-final/000165f0.c)可复核。 | 可作为 LZW 算法对照，不能据此认定原件直接使用 n0.8。该版 FFmpeg 的初始化有独立 `csize` 参数；原件的四参数 C++ 函数从输入首字节取码宽。当前 [`decodeIndices`](../native-recovered/src/gif_codec.hpp#L90-L137) 是本地 C++ 实现，并非调用 `libavcodec`。 |
| [android-gif-drawable / `drawing.c`](https://github.com/koral--/android-gif-drawable/blob/7a4ee0fb8e32414a3b16b96fdc309defccff0688/android-gif-drawable/src/main/c/drawing.c#L86-L120)、[libexif / `exif-data.h`](https://github.com/libexif/libexif/blob/5bc74ae756f01bba42e73281fad67053bc7ac5f7/libexif/exif-data.h#L90-L121) | **功能参考**。前者有原生 GIF 合成，但 disposal=3 可以备份并恢复画布；本库回溯处置方式，按紧邻前帧矩形处理。后者有 EXIF 读写和缩略图接口，但没有本库的 JPEG fd、机型判断和源/目标句柄状态契约。 | 适合做媒体样例和性能的独立对照，没有证据表明它们是 QuickPic 这两个模块的原始代码。 |

**相同签名不等于相同行为。** 三个足以影响调用方的例子：

- [Java `fuCopyFD`](https://github.com/jason840709/QuickPic-Gallery-Mod-2/blob/401413b89c3c32aa2b9b86846e642461df9fdd79/src/com/alensw/jni/JniUtils.java#L192-L237) 把两个 fd 都定位到文件开头，复制后截断、同步，再恢复原偏移。[本库](../native-recovered/src/files.cpp#L29-L40)从两个 fd 的**当前位置**开始，不截断，不回卷，空输入返回 false。
- [Java 扫描器](https://github.com/jason840709/QuickPic-Gallery-Mod-2/blob/401413b89c3c32aa2b9b86846e642461df9fdd79/src/com/alensw/jni/JniUtils.java#L92-L154)按小写字符串存扩展名，重复项后者覆盖；媒体扫描会把回调的目录也计入返回数。[本库](../native-recovered/src/scanner.cpp#L39-L70)按最多四个字节打包、首项优先；媒体计数不含目录。配置 `/Ijpg/Vjpg` 就能区分两者。
- [Java EXIF](https://github.com/jason840709/QuickPic-Gallery-Mod-2/blob/401413b89c3c32aa2b9b86846e642461df9fdd79/src/com/alensw/jni/QuickPicExif.java#L88-L126)把打开时的布尔值作为只读限制，`saveTo` 后重新读取目标、保留源元数据。[本库](../native-recovered/src/exif.cpp#L525-L551)写回受实际 fd 权限约束；`saveTo` 同时将**源句柄**方向设为 1、移除其缩略图。GIF 也有差别：Java 版委托 `Movie` 绘制，本库返回索引缓冲并自行合成。

检索范围：公开 GitHub 仓库与网页索引，关键词包括 `libqpicjni156`、`com.alensw.jni.JniUtils`、`fsScanPictures`、`CheckS3MiniPhotoEOI`、`ff_lzw_decode_init`；再按文件和函数核对。已检查的 [WSTxda](https://github.com/WSTxda/QP-Gallery-Releases/tree/5f4172ce5a19d45e1e45ff12fca01a83d727a2de) 和 [PatrickAlex2019](https://github.com/PatrickAlex2019/QuickPic-Gallery/tree/bce51ed809bf63481568c24f37ce906d5d7066b4) 默认分支快照是发布/更新资料，树中没有这份 JNI 源码。“未找到原 C++”只限本次检索，不包含私有仓库或未索引历史。

## 2. 实施前的 arm64 实验

环境：Android NDK r16b `16.1.4479499`、Clang `5.0.300080`、API 23、`APP_OPTIM=release`。基准提交编出的 ELF64/AArch64 为 338,056 字节、34 个 `Java_*` 导出。以下是三个在临时副本中分别进行的**独立变量**实验。

| 对比项 | 基准构建 | 临时对照与结论 |
| --- | --- | --- |
| **16 KB 页面兼容** | 两个 `PT_LOAD.p_align` 都是 `0x10000`，但 `GNU_RELRO` 结束于 `0x62000`，`.data` 紧随其后，同一 RW 段延伸到 `0x62ab0`。`0x62000 % 0x4000 = 0x2000`：只看 LOAD 会漏掉不合规的可写数据边界。 | 仅增加 `-Wl,-z,max-page-size=16384 -Wl,-z,common-page-size=16384` 后，LOAD 对齐均为 `0x4000`，RELRO 结束与 `.data` 开始均为 `0x58000`，仍有 34 个 JNI 导出。文件增大 8,192 字节。验证的是 ELF 布局，不是上机加载。 |
| **GIF 像素循环** | [`Image::draw`](../native-recovered/src/gif_codec.hpp#L232-L257) 调用 `dst.put(column, y / sample, colors[i])`。在基准 AArch64 反汇编中，回边 `0x11580 → 0x1150c` 包含 `0x11550: sdiv` 和 `0x11568: madd`；每个实际写入的像素都重新计算行地址。 | 仅把 `dstRow = dst.data + size_t(y / sample) * dst.stride` 放到所选行的列循环前，再用 `memcpy(dstRow + size_t(column)*4, &colors[i], 4)` 写像素。新回边 `0x1157c → 0x11520` 内没有除法，行除法留在循环外。该变体通过现有 Windows x64 C++ GIF 像素测试。 |
| **长动画的帧索引** | AArch64 的 [`Frame` / `Palette`](../native-recovered/src/gif_codec.hpp#L143-L158) 在编译器调试信息中分别为 72 / 16 字节。三个缓冲内偏移 `palette.offset`、`dataBegin`、`dataEnd` 均为 `size_t`，但输入已有 256 MiB 上限。 | 仅把这三个**已验证的文件内偏移**存为 `uint32_t`，保留偏移运算、指针、容量和系统 fd 偏移的原宽度；编译期断言上限和 `sizeof(Frame)==48` 成立，主机 GIF 测试通过。少 24 字节/帧；在 262,144 帧上限处，活动帧记录合计少 6 MiB，这不是进程 RSS 实测值。 |

复核表中基准时，在 `0a2beba` 上用 `build_android.py --ndk <r16b路径> --abis arm64-v8a --out <输出目录>`。在 `libs/arm64-v8a/libqpicjni156.so` 上看 `readelf -lW` 的 `LOAD` / `GNU_RELRO` 和 `readelf -SW` 的 `.data`；在未 strip 的 `obj/arm64-v8a/local/arm64-v8a/libqpicjni156.so` 上用 `objdump -dC` 查 `qpic::gif::Image::draw` 的行处理 lambda。优化后的构建在 `obj/` 下多一层 NDK 版本号。表中地址只适用于相应产物。

### 建议的实施顺序

1. **先建立可发布的 arm64 基线。** 保留 r16b 构建旧 `armeabi`，arm64 单独用 NDK r28+；若暂时不能升级，可使用上面在 r16b 验证过的链接参数。两种构建入口均要覆盖：[Android.mk](../native-recovered/jni/Android.mk) 与 [CMakeLists.txt](../native-recovered/CMakeLists.txt)。对最终 ELF 再检查 LOAD、RELRO；对含未压缩 SO 的 APK 再用 `zipalign -c -P 16 -v 4`。基线打包器只装入两种 32 位库并用 `-p` 对齐；优化后的[打包器](../native-recovered/package_apk.py)用 `--include-arm64` 显式选择三 ABI 包。参考 [Android 16 KB 指南](https://developer.android.com/guide/practices/page-sizes)。
2. **先优化 `draw`，再决定是否写 NEON。** 换新工具链后重新看生成代码；若逐像素除法仍在，优先合入按行计算。接着对 `sample==1`、无透明色、256 色完整表评估无分支快路径；它不需要每像素判断索引是否超过 255。全局表可按图像颜色通道顺序展开一次，局部表按实际复用情况缓存，避免给每一帧无条件增加 1 KiB。保留实际 Bitmap stride、透明像素不写、右下角采样、交错行序和 disposal。arm64 已有 [NEON](https://developer.android.com/ndk/guides/cpu-arm-neon)，但 256 项 RGBA 的索引查表不是连续加载；先测连续清屏/调色板转换。LZW 的前缀链和码宽存在前后依赖，不宜作为第一项 SIMD 改写。
3. **按工作负载处理内存和 I/O。** 若长动画是主要负担，再采用紧凑帧记录。[`gifOpenFD`](../native-recovered/src/gif.cpp#L53-L68) 还会先初始化整文件大小的 vector，再 `pread` 覆盖。可对比“一次分配、完整读取成功后才发布”的快照，测冷打开时间与峰值内存。直接换成 `mmap` 会改变打开后源文件被修改时的可见性。对于图库批量读 JPEG，[`nextSegment`](../native-recovered/src/exif.cpp#L380-L395) 逐字节 `read` 寻找 marker，而 [`growFile`](../native-recovered/src/exif.cpp#L428-L444) 每搬 4 KiB 用两次 seek、一次 read、一次 write。可分别测带缓冲读头、普通可定位文件上较大块的倒序 `pread/pwrite`；要保留输入起点、可观察的最终 fd 偏移和写后文件内容，尤其不要把复制接口顺便改成“总是回卷/截断”。
4. **目录扫描看调用开销，而非指令集。** [`classify`](../native-recovered/src/scanner.cpp#L62-L71) 对每个合格后缀获取互斥锁；每个命中还要建 Java 字符串并发起一次 [JNI 回调](../native-recovered/src/scanner.cpp#L150-L164)。先量 `stat`、锁等待、JNI 各占多少。若实测锁显著，再考虑不可变扩展表或带版本的快照；整次扫描只读一次快照会改变并发 `fsInitExtensions` 的可见时机。批量回调若有必要，应作为新 API，保留现有异常、取消和计数语义。`jint` 句柄继续使用 ID，不截断 AArch64 指针。

## 3. 如何判定改动是否值得

- **正确性**：[完整的 177 项 ART 对照](../native-recovered/VERIFICATION.md#双-abi-实测)来自 ARM32 和 x86。本次 ADB 可见设备仅支持 `armeabi-v7a,armeabi`。要补做 arm64 的完整 ART 对照，在两台对应 ABI 的测试设备上，从仓库根目录运行：

  ```powershell
  python native-recovered/exact/rebuild.py --abi armeabi
  python native-recovered/build_android.py --abis arm64-v8a --ndk "$env:ANDROID_NDK_HOME"
  python native-recovered/tests/compare_android.py --arm64-port `
    --reference-serial <ARM32序列号> --serial <ARM64序列号> `
    --reference native-recovered/exact/build/armeabi/libqpicjni156.so `
    --candidate native-recovered/build/libs/arm64-v8a/libqpicjni156.so --out arm64-check.json
  ```

- **性能**：上面的探针用 `app_process -Xint` 比较行为，不是基准测试。用同一台 arm64 真机和同一版发布构建，对每项改动单独 A/B。GIF 把打开、LZW 解码、画布合成分别计时；覆盖全局/局部色表、透明/不透明、采样 1/2/4、整幅/小矩形。目录扫描用有/无元数据标志的大目录，EXIF 分已有与需插入 APP1 的 JPEG。分开报冷热路径、预热后的中位数和 P95、峰值内存；用 [Simpleperf](https://developer.android.com/ndk/guides/simpleperf) 定位 CPU 样本。此次实验确认了布局和指令变化，没有把它们换算成耗时提升百分比。
