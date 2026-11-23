# libqpicjni156.so：ARM / x86 详细静态分析与有限源码恢复

> 本文是前期静态分析记录。后续已完成 34 个 JNI 入口的可编译实现、两份 ELF 的逐字节重组和 Android 双 ABI 运行对照；见[本次交付与实测结果](../../../native-src/VERIFICATION.md)。以下“未重写 / 未运行”描述的是当时的状态。

## 1. 结论

这不是空壳 JNI 库。两份库都包含实际的 JPEG/EXIF 解析与写回、目录/媒体扫描、文件辅助、GIF 容器索引、LZW 解码及像素合成代码。
已经逐项整理 **32 个 DEX native 声明**；两种 ABI 各有 **34 个 Java_* 导出**，多出的 `fuSocketPair`、`fuCopyFile` 没有出现在本 APK 的 native 声明中。
全部接口见 [INTERFACES.md](INTERFACES.md) / [interfaces.tsv](interfaces.tsv)；全动态导出见 [EXPORTS.md](EXPORTS.md)、`exports-x86.tsv`、`exports-armeabi.tsv`。

**完成的是静态分析、可追溯接口清单、完整已发现函数导出、有限算法规格和保真携带原库。没有恢复可替换整个 SO 的 C++ 工程，也没有运行原库。**

| 库 | 字节 | SHA-256 | 动态导出 / Java_* |
| --- | ---: | --- | ---: |
| `lib/x86/libqpicjni156.so` | 43152 | `5277d455bff687ce8749709d22002dc84fcdbde951a9290c2e26fbaa268823df` | 63 / 34 |
| `lib/armeabi/libqpicjni156.so` | 35004 | `e5fd228d0794f113b0988c1087bbdc297d48090732ae6867daa0095443da7340` | 164 / 34 |

两者均为小端 ELF32，无 `.symtab` / DWARF debug section。ARM 多出的导出大量属于 AEABI、软浮点与异常展开，不能说它比 x86 多出 101 个应用功能。
共同 DT_NEEDED 为 `liblog.so/libstdc++.so/libm.so/libc.so/libdl.so`；声明依赖不等于观察到每个库的调用。`libjnigraphics.so` 是另行 `dlopen` 的 Bitmap 桥。
二次复核读取了原 APK 内 ARM ELF 的属性：EABI5、CPU `5TE`、ARM 指令与 Thumb-1。Ghidra `ARM:LE:32:v8` 只是反汇编器配置，不能当成 APK 的 CPU 要求。

## 2. 证据分层与地址

- REA APK 清点：`ev_df11855f6b8a85a08affb56daa0cbc225e4a492f8589f3831736f3af5c372b04`。
- REA JNI：`ev_527bb22690ff4a50281c13db07d7bd64018e4435b69b8ca4a5b65e5bce9d8859`。
- REA x86 导出：`ev_e99f94220cc0c5eaec8fa90b87c0c17d2378741dabac1abe27aafb5d94547660`。
- REA ARM 导出：`ev_0fc0e7265feb4812acc4e86b24c867e53fe538d3fc52f454ebfb40dc7bf24134`。
- 完整记录：`../evidence/android-jni.json`、`../evidence/rea-session-final.bundle.json`。

Windows REA Ghidra P0 明确不支持 ELF 深度分析；以下伪代码/汇编来自**额外的本机 Ghidra 12.1.4 headless 导出**，不是伪造的 REA decompile Evidence。
`ghidra-*-final/metadata.txt` 记录输入 SHA、语言与导入基址 `0x10000`。表格 ELF 地址不等于 Ghidra 地址，也不等于文件偏移；ARM 导出低位还携带 Thumb 标记。
本文源码定位用 `X/` = `ghidra-x86-final/`，`A/` = `ghidra-arm-final/`；每个 `.c` 旁有同地址 `.asm`。

## 3. JNI 加载、句柄与内存契约

Java `com.alensw.jni.JniUtils` 静态块执行 `System.loadLibrary("qpicjni156")`，随后把外部存储根路径传给 `init(String)`。
所见 `init` 缓存 `Integer/Double` 的全局 class 引用与构造器、`File.getPath()` 方法 ID，保存带末尾斜杠的存储根路径，再调用 `gifInit`。
`gifInit` 动态解析 `AndroidBitmap_getInfo/lockPixels/unlockPixels`。`init` 的 Java int 返回值被忽略；实际返回来自该桥接过程，**不是有定义的统一成功码**。
证据：`X/00018580.c`、`X/000172d0.c`；ARM 为 `A/0001593c.c`、`A/0001528c.c`。

没有在本次动态导出表发现 `JNI_OnLoad`；32 个声明都有按名称匹配的导出。但 REA 的 64 个 binding 行仍保留 partial 限制：
**匹配候选存在不等于观察到 System.loadLibrary 成功、RegisterNatives 执行或一次真实 JNI 调用。**
新生成的 `static-contracts.json` 对 32 个声明定位到 68 条直接 `invoke-static` 指令：40 条引用 `JniUtils`，23 条引用其 EXIF 子类 `b.h.c`，5 条引用扫描器子类 `a.al`。后两组沿 DEX 本地父类按完整描述符解析；直接搜索 `JniUtils` 会漏掉这些调用点。

| 静态推断对象 | 观察到的布局/所有权 |
| --- | --- |
| EXIF parser，分配 `0x40` 字节 | fd 副本；大小端/全景/兼容标志；宽高/分量/方向；APP1 缓冲和四个目录指针 |
| scanner，分配 `0x408` 字节 | `+0` 取消字节，`+4` 反射方法 ID，`+8` 起 256 个桶指针 |
| 扩展名节点，`0x0c` 字节 | 类型字符，`+4` 四字节键，`+8` next |
| GIF 对象，分配 `0x39` 字节 | 映射地址/长度/游标、逻辑宽高/总时长/背景色、色表、LZW 状态与帧数组 |
| GIF 帧，`0x28` 字节 | x/y/宽/高、毫秒延时、disposal、透明索引、交错、局部色表、压缩数据地址/长度 |
| LZW 状态，分配 `0x4048` 字节 | 输入/bit 状态、Clear/End/码宽、栈、suffix/prefix 字典和子块剩余量 |

这些是由访问偏移恢复的解释，不是原作者结构体定义。Ghidra 的 `stat/dirent/statfs` 默认类型和某些 C 调用约定标签并不等于 Android Bionic 的真实布局。
**句柄是 32 位指针转 jint，不是 fd，也不是受验证的 handle table。**0 有部分防护，任意非零数值并不安全；生命周期和并发释放主要依靠 Java 调用者。
因此不能复制 SO 到 `arm64-v8a` 目录、或只改 ABI 名称就宣称 64 位移植完成。

## 4. JPEG / EXIF：读取不是通用图片解码

`exifOpenFD` 保存 fd 当前偏移，由 `ExifParser::OpenFD` 从当前偏移检查 JPEG SOI，遍历有界数量的 marker，读取 SOF 尺寸/分量及 APP1。
它不是 PNG/HEIF 的通用 EXIF 库。SOF 读取成功可得到句柄，即使 JPEG 没有 EXIF；所见实现没有使用传入 bool 来选择另一种解析/权限模式。
wrapper 最后恢复原 fd 偏移；parser 通过 `dup` 持有副本。**dup 与原 fd 共享 open-file-description 的偏移，不是独立文件快照。**
依据：`X/000138e0.c`、`X/00012330.c`，对应 ARM `A/000139b4.c`、`A/00013600.c`。

APP1 的 `Exif` 前缀后解析 TIFF `II/MM` 大小端及 `0x2a` 标识；四类目录为 IFD0、IFD1、EXIF、GPS。
`ParseIFD` 对目录边界、条目区和递归深度有检查；ARM 所见递归层数加一后必须 `<5`，目录索引 `<4`。这些检查不等于已证明能抵御全部畸形文件。
Orientation、EXIF/GPS 子目录指针、缩略图偏移/长度等有特殊处理。XMP 路径搜索 Google panorama namespace，只建立全景标志，不是完整 XMP XML 引擎。
另有 Samsung `GT-I8190` JPEG 尾部兼容分支，不能概括成适用于所有设备的修复。
依据：`A/00013244.c`、`A/00013474.c`、`A/00012c34.c`、`X/00012330.c`。

| `exifGetInfo` selector | 静态返回 |
| --- | --- |
| 1 / 2 / 3 | 宽 / 高 / JPEG 分量数 |
| 4 | Orientation 的纯旋转角；3→180、6→90、8→270，其余→0 |
| 10 | 解析到的 panorama 标记 |
| 11 | JPEG 采样/机型兼容标记；并非任意布尔功能开关 |
| 其他 / 空句柄 | 0 |

Orientation 3..8 的 x86 `.rodata` 表实际为 `(180,0,0,90,0,270)`，不能把镜像方向说成完整旋转/镜像矩阵。
`exifGetThumbnail` 按已校验/裁减的 APP1 内缩略图偏移和长度构造 `byte[]`，没有可用数据返回 null。
`exifGetValue` 返回装箱 Integer / Double 或 ASCII `byte[]`；整型读首项，type 7 不是任意原始字节导出。GPS 开关选择 GPS 目录；其他查找依目录/标签条件回退。
`exifGet3RealValue` 固定按 `+0/+8/+16` 读取三个值，至少要求 24 字节；适合 GPS rational 三元组，不能当任意 TIFF 数组 API。除数 0 的所见分支返回 0。
依据：`X/00013bb0.c`、`X/00013c30.c`、`X/00013cb0.c`、`X/00014120.c`。

### 4.1 EXIF 写回与真实参数含义

- `exifSetDegrees` 计算 C 风格 `(jintDegrees+360)%360`：90→6、180→3、270→8，其余→1。
  它修改 Orientation，不旋转像素。已有方向条目时按大小端写 12 字节条目；没有时重建 APP1，必要时扩展文件再写。
- `exifSaveTo(sourceHandle,targetHandle)` 的第二个 int **不是裸目标 fd**。Java `b.h.c` 明确传入另一个 parser 的句柄。
  所见实现把源方向设 1、清除源缩略图引用，重建后写入目标 parser 所持 fd；因此调用也会改变源 parser 的内存状态。
- `RebuildExif` 重算目录/数值区偏移，写入方向及 EXIF/GPS 子目录；缩略图保留有容量/条件限制。不能据此承诺保留全部未知 metadata、MakerNote 或原始 APP1 字节。
- `GrowFile/SaveExif` 使用 seek/read/write 搬移/插入数据；没有事务式临时文件替换或失败回滚保证。返回 false 不能被调用者解释成“原文件肯定没变”。

证据：`X/000146a0.c`、`X/00014940.c`、`X/00012ad0.c`、`X/00013750.c`，
以及 `A/00013c1c.c`、`A/00013ce8.c`、`A/00012f08.c`、`A/0001392c.c`。
尚未进行 big-endian、无 EXIF、多 APP1、GPS、超大 MakerNote、短写/磁盘满样本的运行差分。

## 5. 扫描器与扩展名协议

Java `a.al` 用反射寻找 `(char,int,long,String)->void`，即 `(CIJLjava/lang/String;)V` 的回调，
`fsCreateScanner` 用 `FromReflectedMethod` 保存 method ID；`GetFolderPath` 调用缓存的 `File.getPath`，所以回调目标不是任意普通 Object。
扫描器本身同步 `opendir/readdir` **枚举一层**；更高层递归/任务调度在 Java，不是每次 native 调用都扫描整棵树。

扩展表的输入由 Java 生成 `/Ijpg/Ijpeg/Vmp4...`。只有大写 I/V 类型项有效，扩展键将最多四个字节逐个 OR `0x20` 后打包，
用高字节选择 256 桶并在链表中找完整键。初始化先清旧表、尾插新项；重复键最早项被查询命中。
它不是 locale-aware lowercase：如 `[` 与 `{` 会碰撞；高位字节 x86 有符号 char 与 ARM 无符号 char 有差异。普通 ASCII 图片/视频后缀一致。
初始化会截断长后缀，但查询拒绝超过四字节的后缀，不能把“接受配置”误当“能扫描该长扩展名”。
依据：`X/00014aa0.c`、`X/00014c30.c`、`X/00015400.c`，ARM `A/00013de6.c`、`A/00013e28.c`。

### 5.1 flags、取消与返回码

| 位 | 已观察到的 native 用途 |
| --- | --- |
| `0x01` | `fsScanPictures` 同时回调直接子目录 D；并影响取消检查与空结果条件 |
| `0x02` | 接纳点开头的隐藏名称，但仍排除 `.` / `..` |
| `0x08` | 媒体扫描前检查当前目录 `.nomedia`，存在则 -3 |
| `0xf0` 非零 | 需要 stat 元数据；否则对应回调字段可为 0 |

目录回调类型为 D，媒体为扩展表 I/V；回调最后一个参数是叶名称，Java 侧与父路径合成文件模型。
时间/大小按 native ABI 传入 int/long；不能把 Ghidra 默认 POSIX 结构里误命名的 `st_ctim/f_ffree` 字面照抄成 Android 业务字段。
`d_type` 优化、stat 回退及符号链接处理在两个扫描函数并不完全相同；不能声称对任意文件系统都有相同枚举结果。

| 接口 | 成功结果 | 负数边界 |
| --- | --- | --- |
| `fsScanFolders` | 目录回调数 | -1 空句柄；-2 路径；-3 opendir；-4 分配/JNI 回调失败 |
| `fsScanPictures` | 媒体回调数，不把 D 算入其中 | -1 空句柄；-2 路径；-3 `.nomedia`；-4 opendir；-5 取消/回调失败；-6 特定空结果条件 |

`fsCancelScan` 只写首字节，不中断系统 IO，也不自动复位。媒体扫描在 `flags&1` 路径约每 300 个枚举项检查，
目录扫描所见循环没有同样取消检查；未看到锁/原子同步协议。JNI 回调异常的所见路径会检查并清除异常，改用负返回码。
这些返回值不能统一改成“成功”，也不能把 -6 一概解释成目录不存在。
依据：`X/00014ec0.c`、`X/00014ed0.c`、`X/00015400.c`；Java `a.al` 和 `a.e.a(char,int,long,String)`。

## 6. 文件辅助：容易被重写改变的边界

`fuCopyFD` 复用复制内核 `X/00016060.c`：每次读 8192 字节、一次 write 同样长度，从两个 fd 的**当前位置**开始，不 rewind、不 close。
累计复制量必须为正才返回 true，所以空文件为 false；短写直接失败且不重试；已复制一部分后再发生 read 错误仍可能返回 true。
`fuGetFileSize` 返回 64 位 size，`fuGetFileTime` 返回 32 位 POSIX 秒；stat 失败都返回 0，和空文件/纪元时间不可区分。
`fuGetAvailBytes` 是块大小乘可用块数。应按 Android ABI 的成员偏移理解，不能照抄 Ghidra 通用 `statfs.f_ffree` 名称。
`fuHasNoMedia` 用 access 检查当前/祖先目录 `.nomedia` 的存在，不读其内容，也不是媒体加密；路径处理有固定栈缓冲边界。
依据：`X/000161c0.c`、`X/00016260.c`、`X/000162f0.c`、`X/000163a0.c`、`X/000164c0.c`、`X/00015ee0.c`。

额外导出的 `fuSocketPair` 静态表现为 AF_UNIX/SOCK_STREAM 与 int 数组输出；`fuCopyFile` 打开路径后复用复制内核。
两者均无本 DEX 声明，参数只能从 JNI 槽位/调用推断；后者未见 O_TRUNC，创建 mode 的原型/值也不能安全照抄。
它们不是已证实可从本 APK Java 直接调用的功能，更不能从 socketpair 名称推断库有远端传输协议。

## 7. GIF 容器与帧索引

`gifOpenFD` 保存 fd 偏移，取全文件长度，`mmap(PROT_READ,MAP_PRIVATE)` 从文件 0 偏移映射，再恢复 fd。
它检查 GIF87a/89a、逻辑屏幕宽高及全局色表，反复 `FindNextFrame` 建立所有帧记录；无帧则释放并返回 0。
bool 控制 Bitmap / int[] 所需的调色板颜色通道打包顺序，**不是“只读”“取消”或“是否动画”的标志**。
Java `b.h.d` 根据系统版本选择 Bitmap 与 int[] 路径；还会把只有一帧的文件排除出动画播放器。
结合当前 minSdk 23，正常 Java 入口的版本条件会选 Bitmap；旧 int[] 路径的保留不等于本包在受支持系统上实际走过它。
依据：`X/000173f0.c`、`A/00015670.c`、Java `b.h.d`。

帧索引保存帧矩形、局部色表、透明索引、交错标志、disposal、图像数据起点和长度。
GCE 延时以厘秒读入：大于 1 时乘 10 变成毫秒；0/1 或未指定时用 **100ms**。总时长为累加，而非把循环次数乘入播放时长。
Application/Comment/PlainText 等扩展主要按块跳过；未在所读链证明 Netscape 循环次数被作为播放契约消费。
`gifGetFrameCount/ImageWidth/ImageHeight/Duration` 是对象字段读取；句柄为空时返回 0，不是统一空桩。
依据：`X/00016870.c`、`X/00017930.c` 至 `00017990.c`；ARM `A/00015030.c`。

### 7.1 LZW 内核

`ff_lzw_decode_init` 接受的最小码宽范围是 1..11，设置 Clear=`1<<min`、End=Clear+1、下一个字典码=Clear+2、初始码宽=min+1。
GIF 路径使用 mode 0，按 LSB-first 从长度前缀子块读 bit；字典为 prefix/suffix，包含 Clear/End、KwKwK、分段输出栈和最高 12 位增宽。
另有 mode 1 的 early-change 参数，未据此恢复或宣称完整 TIFF LZW 支持。
依据：`X/00016520.c`、`X/000165f0.c`；ARM `A/00014a80.c`、`A/00014af4.c`。

`gifAllocBuffer` 分配的是**一字节像素索引缓冲**，不是 ARGB 数组。`gifDecodeFrame` 把解码像素数限制在帧面积/逻辑画布面积以内；
短输出在适用透明索引条件下可补值，函数最后返回帧延时。因此非零返回不能证明压缩数据完整或输出每个像素正确。
Java 分配两个原逻辑画布面积大小的索引缓冲，后台解码与绘制分开；这些缓冲由 Java 单独 `gifFreeBuffer`，不由 `gifClose` 顺便释放。
依据：`X/00017390.c`、`X/000173c0.c`、`X/000179c0.c`、Java `b.h.d:102–116,151–166`。

### 7.2 像素合成与安全边界

`gifDrawFrame` 经 AndroidBitmap_getInfo/lockPixels/unlockPixels 写 RGBA_8888；`gifDrawFrame2` pin int[] 后进入对应合成路径，最后以 mode 0 release。
合成处理帧矩形裁切、透明索引、局部/全局色表、GIF 四遍交错和背景色。
前帧 disposal=2 时清背景；对 disposal=3 有向前查找/跳过逻辑，但未见独立完整“上一画布快照”恢复机制。
所以它依赖按顺序维护的画布，不能宣称任意随机跳帧都能得到正确的标准 GIF 结果。
`gifSetBkColor` 只覆盖背景颜色字段，没有通用 alpha 混合。

采样算法用 `sample-1` 的 bitmask 和右移 log2，因此实际依赖 2 的幂采样约定；Java 降采样按宽高减半。
`gifDrawFrame2` 最后的 int 是采样倍率，不是调用者自定义 stride；本路径没有完整数组长度/容量防护。
依据：`X/00017b10.c`、`X/00018050.c`、`A/00014760.c`、`A/000154b8.c`。

审计候选包括：x86 `gifOpenFD` 的所见映射成功条件只与 0 比较，不能替代标准 MAP_FAILED 检查；
数组容量、采样 0/非 2 幂、色表索引、极端面积和畸形子块还需专门验证。
这些是静态风险/契约缺口，**没有构造动态利用、没有让原 SO 处理畸形输入**。规格模型为非法数据增加的安全收敛不冒称原行为。

## 8. ABI 差异与全部导出覆盖

| 分组 | DEX 声明数 | 两种 ABI 共有的 Java_* 数 |
| --- | ---: | ---: |
| 初始化 / EXIF / 扫描 / 文件 / GIF | 1 / 8 / 6 / 5 / 12 | 32 |
| DEX 未声明的额外文件 JNI 导出 | 0 | 2 |
| 合计 | 32 | 34 |

ARM 的 164 个动态导出另含 72 个编译器/异常展开运行库分类项，以及比 x86 更少内联的 EXIF/GIF/C++ helper。
`catalog-summary.json` 给出全部类别计数，逐导出 TSV 都有原始地址/大小、解释、覆盖标记和伪代码定位；没有把链接边界符号当函数。
最终 Ghidra 清点 x86 120 个已发现函数记录（58 local、62 thunk），ARM 329 个（163 local、166 thunk）。
所有目录行均有成功导出标记，但包含 PLT/外部跳板和运行库；**这不是发现了 449 个独立应用算法，也不是所有机器字节已正确归属函数**。
32 个 DEX 声明都有双 ABI 静态对应，关键 EXIF、扫描、复制、GIF/LZW 路径经两者核对；非 ASCII char signedness 已明确保留为差异。
二次复核确认全部 50/151 个 `STT_FUNC` 导出有分析入口；Ghidra 最终导出的 7,832/8,291 条指令字节均与 APK 内原 SO 对应位置一致。31/37 个空汇编项是没有文件支持的导入符号分析代号。这个核对验证位置与字节，不验证伪代码语义或未导出字节。机器结果见 [recheck-results.json](../recheck-results.json)。

## 9. 反编译告警、修正与验证

保留了基础、typed、reviewed、final 导出，避免把后续分析假设伪装成原始事实。`ExportNative.java` 的修正只作用于分析数据库元数据：

1. 为 x86 `0x1176b` 指定 PIC `get_pc_thunk_bx` fixup，使 GOT 引用恢复到正确全局/字符串。
2. 从 DEX 和 call-site ABI 约束 JNI 参数/返回值；helper 原型仍标记推断，不等于恢复了原 C++ 头文件。
3. 对 JPEG marker 与 GIF block 的三个有限 x86 switch 表增加显式边/override，保留原 `.asm` 供复核。
4. 修正脚本现增加样本 SHA-256 闸门，拒绝把这些固定地址用于其他二进制。没有修改原 SO。

历史日志的 `Failed to find entry point for subroutine containing 00014940` 是自动子例程入口分析警告，不是整个 headless 进程或后续导出失败。
已单独核查它对应 `exifSaveTo` 的两种 ABI：最终函数存在、有实际伪代码，并与原 ELF 导出及指令范围交叉对应。
核查中还修正了一个**校验器自己的错误假设**：ELF 符号跨度不必等于 Ghidra 非连续指令体大小。
x86 该符号跨度 302 字节、指令体 291 字节；差值是 ELF VA `0x496a` 的 `8db600000000` 和 `0x4a43` 的 `908d742600`，共 11 字节对齐 NOP。
现在逐地址核查指令范围，并只接受这两段实测字节，不用笼统“允许缺代码”掩盖问题；ARM 此函数没有相同缺口。

`python analysis/native/verify_analysis.py` 当前通过 **295 项静态一致性检查**：
原 SO 哈希、32 个 DEX 声明、64 个 binding 候选、68 个导出候选、双 ABI 全部 63/164 个导出名字/地址/大小、
接口表/导出表完备性、引用文件存在，以及上述告警函数的指令/符号/对齐区域。
检查结果保存在 `consistency-checks.json`；它不是原库运行测试，也不能证明每行伪代码都正确。

## 10. 已恢复的独立规格与未完成项

[本仓库的 `native-src/`](../../../native-src/) 提供可读 Python 规格：扩展名四字节键/首项优先、隐藏名过滤、EXIF 角度映射、GIF 模式 LZW。
16 个用例涵盖固定 GIF 字节、KwKwK、字典增宽至 12 位、跨子块 bit 保持、Clear、分段输出、长度边界和 ABI char 差异。
已通过真实 Android Studio MCP 的 Gradle `check` 调用运行；没有装载、模拟或执行原 SO，也没有把规格悄然替换进 APK。
对非法/截断输入做了更严格的有界处理，完整 GIF 容器/画布合成、JNI、FD 系统调用和 JPEG/EXIF 写回**未重写**。

第二阶段另在 `OpenPic/recovered-core/` 增加 Java `JpegMetadata`，只覆盖 JPEG SOF 与 TIFF IFD0 Orientation 的只读路径（selector 1/2/3/4 的一部分）。48 个独立断言通过；它保留 Orientation 原值供上层处理镜像，但不会替代全部 EXIF、FD、GPS、缩略图、XMP、写回及 OEM 兼容逻辑，也未接入 APK。

| 原始问题 | 回答状态 |
| --- | --- |
| 库身份、全部动态导出、全部 DEX native 声明 | 已回答，完整清单可复算 |
| 业务子系统、关键算法、Java/native 契约 | 已给出详细静态解释；类型和间接行为保留限制 |
| 原始 C++ 源码/构建脚本/精确依赖历史 | 未恢复；伪代码不是原作者源码 |
| 64 位 NDK 替代库 | 未完成；没有伪造 arm64-v8a/x86_64 产物 |
| 与原 SO 的运行差分、像素/EXIF 写回正确性、模糊测试 | 未验证 |
| 第一阶段保真工程 | 两份原 SO 字节原样保留，全量 APK 离线保真比较通过 |

后续应先建立原库的隔离 32 位样本对照，再逐模块实现可维护 C++/Java：
冻结句柄/反射回调/错误码、大小端与 GPS 样本、GIF disposal/透明/交错/采样、短写/不可 seek fd/磁盘满，
最后再考虑 64 位句柄表与新的 JNI/NDK 工程。不能直接把本目录 `.c` 伪代码编译链接后宣布复原全部 native 功能。
