# 稳定版 `libqpicjni156.so`：精确机器码重组

此工程从已核对的逐函数指令编码、ELF 表和剩余具名区间重组 **x86、armeabi** 两份原布局 SO。两份输出均与稳定版原件逐字节相等。用途是保留和复核 JNI 以外的 C++ / 运行库 ABI、代码地址、数据和初始化信息。**这是编码重组，不是原作者源码，也不是重新编译 C++。**

## 构建与发布

在含 `docs/` 和 `native-recovered/` 的 OpenPic 工程根执行，只需 Python 3.8+ 标准库：

```sh
python native-recovered/exact/rebuild.py
```

输出为 `native-recovered/exact/build/{x86,armeabi}/libqpicjni156.so`，各自的 `coverage.json` 给出 SHA-256、指令数和逐 section / 文件间隙覆盖。`--abi x86` 或 `--abi armeabi` 可单独构建；`--docs DIR` 可指定下述便携分析目录。构建不需要 APK、原 SO、Ghidra、NDK 或网络。

如需带离工作区，运行：

```sh
python native-recovered/exact/bundle.py
```

这会生成 **`native-recovered/exact/build/openpic-exact-sources.zip`**。脚本在空临时目录解包，仅凭包内输入重新运行构建、回读两份产物验证固定 SHA，成功才发布 ZIP。解压后从包根执行上面同一条构建命令。归档内没有 SO；工作树中也无需再维护一份反汇编副本。

## 实测覆盖

“指令”仅计两个 `final/` 逐函数列表中有地址、编码、助记符、且受文件支持的行。下表分别按**整个文件**和**可执行 section**（`.text` + `.plt`，不是整个可执行 `PT_LOAD`）计数。

| ABI | 指令行 | 整个文件：指令 + 其余 = 总字节 | 可执行 section：指令 + 未被列表解码 = 总字节 |
| --- | ---: | ---: | ---: |
| x86 | 7,832 | 28,622 + 14,530 = 43,152（指令 66.33%） | 28,622 + 2,028 = 30,650（指令 93.38%） |
| armeabi | 8,291 | 19,048 + 15,956 = 35,004（指令 54.42%） | 19,048 + 968 = 20,016（指令 95.16%） |

| ABI | `.text` / `.plt` 指令字节 | 整个文件的其余字节：结构化 ELF 表 + 区间补证 | 稳定原件 / 重组产物 SHA-256 |
| --- | ---: | ---: | --- |
| x86 | 28,424 / 198 | 6,770 + 7,760 | `5277d455bff687ce8749709d22002dc84fcdbde951a9290c2e26fbaa268823df` |
| armeabi | 18,616 / 432 | 12,089 + 3,867 | `e5fd228d0794f113b0988c1087bbdc297d48090732ae6867daa0095443da7340` |

其余字节包括动态链接/展开元数据、常量、数据、对齐和可执行区内未归属的字节。未被函数列表解码的范围也可能含指令；表中不把它们推定为代码或填充。两份 `.bss` 均为 32 个仅占内存的字节，不占文件也不参与上述字节数。

## 输入与复核方法

1. **指令来源。** 直接读取 [`ghidra-x86-final`](../../docs/analysis/native/ghidra-x86-final/) 与 [`ghidra-arm-final`](../../docs/analysis/native/ghidra-arm-final/) 下的 `metadata.txt`、`functions.tsv`、`*.asm`。这些是 Ghidra 12.1.4 本机导出；`symbols.tsv` 随便携包提供，便于查标签。120 / 329 个列表与函数清单逐项核对，其中 31 / 37 个为 `PT_LOAD` 内存范围之外的空占位列表，只保留名字，不产生文件字节。其余 **89 / 292** 个列表中的每一行都参与写入。`*.layout.json` 的 `named_asm_sha256_lf` 固定文件名、函数名、地址、助记符和编码（统一行尾）；真正写机器码用的是编码列。
2. **地址映射。** 对每行取 `ELF VA = Ghidra VA − metadata.Image base`（两份均为 `0x10000`），在唯一且可执行的 `PT_LOAD` 的 `p_filesz` 内计算 `file_offset = p_offset + ELF VA − p_vaddr`，再要求与可执行 section 的地址和完整行宽一致。例如 [x86 `ParseIFD`](../../docs/analysis/native/ghidra-x86-final/00011780.asm) 的 `00011780  55  PUSH EBP` 写入文件 `0x1780`；[ARM `RebuildExif`](../../docs/analysis/native/ghidra-arm-final/00012f08.asm) 的首行 `00012f08  a64b  ldr r3,[0x000131a4]` 写入 `0x2f08`。其 ELF 动态符号值 `0x2f09` 保留 Thumb 标志，不拿这个奇数值当指令地址。
3. **ELF 结构。** 复用 [`elf-x86.json`](../../docs/analysis/native/elf-x86.json) / [`elf-armeabi.json`](../../docs/analysis/native/elf-armeabi.json) 中的 section 与按原序的 `.dynsym` 字段；不打开 JSON 中记录的历史绝对路径。[x86](sources/x86.layout.json) / [armeabi](sources/armeabi.layout.json) 补充程序头、表位置、`DT_*`、具名 `SHT_REL` 记录和 GOT / init / fini 数组。按 ELF32 小端字段生成 Ehdr、Phdr、Shdr、`.dynsym`、`.dynstr`、`.shstrtab`、SysV `.hash`、`.dynamic`、`.rel.*` 等；保留原符号索引、符号值和重定位顺序。两份原件的 `.dynstr` 可由按符号表顺序的名字及 NEEDED/SONAME 构成；`.shstrtab` 的 `.plt` 复用 `.rel.plt` 后缀。`.hash` 从动态符号名重算。
4. **剩余区间。** [x86](sources/x86.ranges.tsv) / [armeabi](sources/armeabi.ranges.tsv) 只记录以上两类写入的补集，每行指定 section 或 `<file-gap>`、绝对文件偏移、长度及载荷（`hex`、显式 `zero`、带 NUL 的 `cstring` 或小端 `le32`）。包括 x86 `.eh_frame*`、ARM `.ARM.exidx/.ARM.extab/.ARM.attributes` 等。字符串和字的分组只表示存储法，不推断高级类型。
5. **完整性。** 每个文件字节必须恰有一个写入来源。缺少列表、无效映射、越过 section、重复写入（即使字节相同）、未覆盖区间（包括零）和最终 SHA 不符均拒绝输出。检查通过后才写两份 SO；不会以原 SO 或旧输出兜底。

### 可单独核查的 ABI 细节

| ABI | `.dynsym` 总条目 / 动态导出 / `Java_*` | `.rel.dyn` / `.rel.plt` | `.init_array` / `.fini_array` 的文件内字值 |
| --- | ---: | ---: | --- |
| x86 | 96 / 63 / 34 | 13 / 31 | `[0]` / `[0x16c0, 0]` |
| armeabi | 203 / 164 / 34 | 19 / 36 | `[0]` / `[0x2af8, 0]` |

例如 `.fini_array` 的首槽，x86 在 ELF VA `0xae40`（文件 `0x9e40`）有 `R_386_RELATIVE`，armeabi 在 ELF VA `0x8e10`（文件 `0x7e10`）有 `R_ARM_RELATIVE`。重组只复现文件态的槽值和重定位表，不执行初始化。原 ELF 已剥离 `.symtab` 和调试信息：动态表中真实存在的 C++ 修饰名、运行库符号及其代码/布局得以保留；Ghidra 生成的内部标签不是失去的原始私有名称。已有 REA 导出记录可在工作区 [REPORT.md §2](../../docs/analysis/native/REPORT.md) 对照，逐指令编码的来源是上述 Ghidra 列表。

### 持有原件时复做取证（可选）

从工程根执行，参数目录须含 `x86/libqpicjni156.so`、`armeabi/libqpicjni156.so`：

```sh
python native-recovered/exact/capture.py ../analysis/extracted/lib --check
```

`capture.py` 先核固定原件 SHA；对**每个指令行和每张重组表**直接比对原文件对应字节；只允许从未覆盖区间提取补证。最后验证全文件逐字节相等，并比较重新生成的四个补证文本与 `sources/`。取证结果写在 `build/captured/`，不改发布输入。常规构建不调用这个脚本。
