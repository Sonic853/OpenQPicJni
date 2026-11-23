# 稳定版 `libqpicjni156` 恢复与实测

**两份原 ELF 可从文本材料逐字节重组；可维护的 C++ 实现覆盖相同的 34 个 Java JNI 入口。** 恢复基准是 `OpenPic_stable.apk`（SHA-256 `23ed7071608dc05465c6885a98c5884478defddc9731580929533bd3d9a6b107`）内的 `armeabi` 和 `x86`。

## 交付物

- [独立源码包](../dist/native-recovered/qpicjni156-sources.zip)：C++、NDK/CMake 构建文件、JNI 对照探针、两种架构的逐函数汇编/伪代码、精确重组材料及验证记录。解包后可用 `python native-recovered/build_android.py --ndk <r16b>` 编译 JNI，或 `python native-recovered/exact/rebuild.py` 重组原 ELF。
- C++ 编译产物：[armeabi](../dist/native-recovered/libs/armeabi/libqpicjni156.so) · [x86](../dist/native-recovered/libs/x86/libqpicjni156.so) · [由同一源码移植的 arm64-v8a](../dist/native-recovered/libs/arm64-v8a/libqpicjni156.so)。NDK `16.1.4479499`，目标 API 23；[构建清单](../dist/native-recovered/build-manifest.json)含每个产物的完整符号列表与哈希。
- [包含两份重建 32 位库的调试 APK](../dist/native-recovered/OpenPic-recovered-debug.apk)：SHA-256 `61ad5dca466f8d6d05050150dae702554174dd094e1c7ce7357e04778b23ccaf`。已验证调试签名、ZIP 对齐和每个原有条目的内容。

## 双 ABI 实测

在 Android 6.0 / API 23 上，对每个 ABI 分别用新的 ART 进程（`app_process32 -Xint`）加载原库、源码库；两者接受同一份 Java 探针及相同的输入。探针对 **34 个 JNI 入口均有实际调用**；包括真实 `android.graphics.Bitmap`、`int[]`、反射回调和文件描述符。每项记录含原值与重建值。

| ABI / 记录 | 对照项 | 原样相同 | 仅 Orientation 填充不同 | 其他差异 |
| --- | ---: | ---: | ---: | ---: |
| [armeabi](verification/android-armeabi.json) | 177 | 174 | 3 | 0 |
| [x86](verification/android-x86.json) | 177 | 172 | 5 | 0 |

差异项是**写后整个 JPEG 的原始摘要**。原函数写出 12 字节方向条目，但 `SHORT[1]` 只使用值区的前两字节，重建版将剩余两字节写零。探针按 TIFF 端序查找 IFD0 中的 `0x0112`，只归零这个条目的两个填充字节，再对**整个文件**求 SHA-256。以上 3 / 5 项归一化后全部相同；JSON 同时保留原始摘要。GIF 像素、缩略图、其他 TIFF 字段及 JPEG 扫描数据均未做此归一化。

实测要点：

- JPEG：大小端、无 APP1 / 无方向、带起始偏移的 fd、GPS 三元组、缩略图、原位写方向、重建 APP1 和跨句柄保存。核对写后文件、重新打开后的取值及 fd 位置。
- GIF：真实像素画布，透明、局部色表、交错、disposal 2/3、1×/2× 采样、字典自引用、跨子块、增长到 12 位再 Clear。三帧样本在四种绘制/采样组合下均返回 `100/120/30 ms`，总时长 `250 ms`。
- 扫描与文件：目录/媒体回调、隐藏名、mtime/大小、`.nomedia`、第 300 项取消、回调抛异常、4 GiB + 17 字节的稀疏文件、偏移复制及 socketpair 实际收发。相同非 ASCII 扩展名样本在 ARM 返回 `V`、x86 返回 `I`；重建库保留了这一区别。

上述运行结果只属于稳定版两种 32 位 ABI。新的 arm64 移植版通过了 NDK 编译、链接及 REA 导出检查；当前 Windows 模拟器未能提供可用的 AArch64 ART，因此未记为运行通过。另已用 CMake/Ninja 构建 x86，根项目 `gradlew --offline check` 的原 APK 保真检查与既有 Java/Python 用例均通过。

## 精确重组与 REA 证据

| 基准 | 指令编码行 | 指令字节 + 其他文件字节 | 原件与重组 ELF 相同的 SHA-256 |
| --- | ---: | --- | --- |
| armeabi | 8,291 | 19,048 + 15,956 = 35,004 | `e5fd228d0794f113b0988c1087bbdc297d48090732ae6867daa0095443da7340` |
| x86 | 7,832 | 28,622 + 14,530 = 43,152 | `5277d455bff687ce8749709d22002dc84fcdbde951a9290c2e26fbaa268823df` |

原件不需要放在构建目录里。程序按 ELF 映射写入已核对的指令编码，生成动态符号、重定位等表，再补齐具名剩余区间，每个文件字节恰有一个来源。未解码区间保留字节，不推测其高级语义。见[精确重组说明及独立复算方法](exact/README.md)。

[REA 完整证据包](verification/rea-stable.bundle.json)保留以下可复查记录。JNI 声明、导出、ELF 身份及设备资料由 REA 给出；逐函数伪代码/汇编来自本机 Ghidra 12.1.4 headless（Windows REA Ghidra P0 不承接 ELF）；运行输出来自上面的 ART 探针。

| 事实 | REA Evidence ID |
| --- | --- |
| 原 APK 与重建 APK：32 个类名/方法名/描述符集合一致；每份 APK 两 ABI 共 64 个静态命名匹配 | `ev_59584affef6546214c5ef8ec06daf170b01a6008f767bfc4e2d891336f3f655c` · `ev_9b46d8cd958cd83ab2ce1cdf8395ad9efee5c267f718154120d9bf273ea52323` |
| 原 `armeabi` / `x86`：动态导出 164 / 63，各 34 个 `Java_*` | `ev_0fc0e7265feb4812acc4e86b24c867e53fe538d3fc52f454ebfb40dc7bf24134` · `ev_ebcc089238e4028fb43031bb117c4decde091e8b58944b13da508376fafebfd6` |
| C++ 重建 `armeabi` / `x86`：各 34 个同名 `Java_*`，另有释放全局引用的 `JNI_OnUnload` | `ev_15310b2475613fec086e65dfa69380ac8756fb9942344295d36c13fe5e7e58a1` · `ev_98c3d287551be37fa1774b2ca66440c930d6f5eed8fdf75471e44eb3786cbf6b` |
| 独立编译的 arm64 移植版：相同 34 个 JNI 名称，DEX 句柄仍为 `int` | `ev_0f4546e26e69fec43936b11d82b62775c10493c6eda8d58a6f8255cd87f331bd` |
| 重新打开精确重组产物、检查初始化表：原 ELF 摘要；`.fini_array` 首槽分别为 `0x2af8`、`0x16c0` | `ev_63d5e67116097dfbd733365d0728a8bcc92f0e9d0c90d48828e1d1a6cd09032c` · `ev_9d79e97df8ef9ae0cee273dd6c7b0dce2ca5f5af8b84d55fed4d3220bd903094` |
| 双 ABI 运行环境：AOSP API 23，模拟器 ARM / x86 | `ev_cb264f09c80b8000901255ae118e38e75986dd0ddb18d0e3a527e24bc78782b4` · `ev_76e338664122c2f6b18dea649170998b6848314a31543f093a0a1eee2f9c491e` |

## 适用范围

要保留原私有 C++ ABI、编译器辅助和所有机器码路径，请使用精确重组产物。C++ 源码版恢复的是 JNI 业务行为：`int` 句柄改为类型化 ID、GIF 文件改用有界快照、`init` 的返回值表示 Bitmap 桥是否就绪（原 Java 忽略它），新建文件显式设置权限。具体界限见 [EXIF](tests/exif_cases.md)、[GIF](tests/gif_contract.md)、[文件和扫描](tests/scanner_files_contract.md)。

这些对照覆盖所列样本；磁盘故障、并发修改、其他 Android/OEM 版本和整套应用 UI 仍属未验证范围。精确重组的字节一致与 C++ 源码版的行为对照，是两种不同的结论。
