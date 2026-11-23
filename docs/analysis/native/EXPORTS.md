# x86 全部 63 个动态导出逐项分类

地址为ELF虚拟地址（Ghidra显示地址另加0x10000）。符号/地址由原ELF解析并与REA导出记录交叉核对；分类是独立静态解释。

|序号|ELF地址|大小|符号|分类|静态说明|
|---:|---|---:|---|---|---|
|1|0x1780|2985|[`_ZN10ExifParser8ParseIFDEPKhS1_S1_ii`](ghidra-x86-final/00011780.c)|EXIF内部C++|JPEG/TIFF/IFD读取、目录存储或APP1重建；见REPORT EXIF章节|
|2|0x2330|1949|[`_ZN10ExifParser6OpenFDEib`](ghidra-x86-final/00012330.c)|EXIF内部C++|JPEG/TIFF/IFD读取、目录存储或APP1重建；见REPORT EXIF章节|
|3|0x2ad0|3193|[`_ZN10ExifParser11RebuildExifEv`](ghidra-x86-final/00012ad0.c)|EXIF内部C++|JPEG/TIFF/IFD读取、目录存储或APP1重建；见REPORT EXIF章节|
|4|0x3750|388|[`_ZN10ExifParser8GrowFileEiji`](ghidra-x86-final/00013750.c)|EXIF内部C++|JPEG/TIFF/IFD读取、目录存储或APP1重建；见REPORT EXIF章节|
|5|0x38e0|480|[`Java_com_alensw_jni_JniUtils_exifOpenFD`](ghidra-x86-final/000138e0.c)|EXIF|JPEG SOF读取成功时返回ExifParser*转jint；否则0|
|6|0x3ac0|225|[`Java_com_alensw_jni_JniUtils_exifClose`](ghidra-x86-final/00013ac0.c)|EXIF|释放目录/APP1缓存、close副本fd、delete|
|7|0x3bb0|116|[`Java_com_alensw_jni_JniUtils_exifGetInfo`](ghidra-x86-final/00013bb0.c)|EXIF|1宽/2高/3分量数/4角度/10全景标记/11采样兼容标记|
|8|0x3c30|124|[`Java_com_alensw_jni_JniUtils_exifGetThumbnail`](ghidra-x86-final/00013c30.c)|EXIF|从APP1缓存按JPEG缩略图偏移和长度复制byte[]|
|9|0x3cb0|1136|[`Java_com_alensw_jni_JniUtils_exifGetValue`](ghidra-x86-final/00013cb0.c)|EXIF|Integer/Double/ASCII byte[]；GPS或IFD0→EXIF→IFD1查找|
|10|0x8a70|106|[`_Z12NewByteArrayP7_JNIEnvPKvi`](ghidra-x86-final/00018a70.c)|JNI值构造|byte[]复制或Integer/Double装箱|
|11|0x8a20|70|[`_Z15NewDoubleObjectP7_JNIEnvd`](ghidra-x86-final/00018a20.c)|JNI值构造|byte[]复制或Integer/Double装箱|
|12|0x89d0|66|[`_Z16NewIntegerObjectP7_JNIEnvi`](ghidra-x86-final/000189d0.c)|JNI值构造|byte[]复制或Integer/Double装箱|
|13|0x4120|1396|[`Java_com_alensw_jni_JniUtils_exifGet3RealValue`](ghidra-x86-final/00014120.c)|EXIF|按+0,+8,+16读取三个实数到double[3]|
|14|0x46a0|659|[`Java_com_alensw_jni_JniUtils_exifSetDegrees`](ghidra-x86-final/000146a0.c)|EXIF|90→6/180→3/270→8/其他→1；改Orientation或重建APP1写回|
|15|0x4940|302|[`Java_com_alensw_jni_JniUtils_exifSaveTo`](ghidra-x86-final/00014940.c)|EXIF|源方向置1、移除源缩略图引用、重建后写入目标fd|
|16|0x4a70|48|[`_ZN7_JNIEnv14CallVoidMethodEP8_jobjectP10_jmethodIDz`](ghidra-x86-final/00014a70.c)|JNI C++薄封装|按JNI函数表槽位转发；含varargs/V调用封装|
|17|0x4aa0|173|[`Java_com_alensw_jni_JniUtils_fsCreateScanner`](ghidra-x86-final/00014aa0.c)|扫描|FromReflectedMethod缓存jmethodID；返回0x408字节扫描器指针|
|18|0x4b50|210|[`Java_com_alensw_jni_JniUtils_fsDestroyScanner`](ghidra-x86-final/00014b50.c)|扫描|释放256桶链表及扫描器|
|19|0x4c30|645|[`Java_com_alensw_jni_JniUtils_fsInitExtensions`](ghidra-x86-final/00014c30.c)|扫描|清空旧表；I/V类型+最多4字节OR0x20键；重复项首项胜|
|20|0x4ec0|15|[`Java_com_alensw_jni_JniUtils_fsCancelScan`](ghidra-x86-final/00014ec0.c)|扫描|只写扫描器首字节|
|21|0x4ed0|1328|[`Java_com_alensw_jni_JniUtils_fsScanFolders`](ghidra-x86-final/00014ed0.c)|扫描|同步枚举直接子目录并回调D；返回目录回调数|
|22|0x8920|163|[`_Z13GetFolderPathP7_JNIEnvP8_jobjectR7StringTIcE`](ghidra-x86-final/00018920.c)|路径辅助|从File.getPath获得UTF-8字节并追加末尾斜杠|
|23|0x5400|2777|[`Java_com_alensw_jni_JniUtils_fsScanPictures`](ghidra-x86-final/00015400.c)|扫描|同步枚举媒体；flags&1同时回调子目录D；返回媒体数|
|24|0xb020|4|`g_cchSDPath`|全局数据|JNI缓存、存储路径或AndroidBitmap函数指针；见REPORT结构表|
|25|0xb040|1021|`g_szSDPath`|全局数据|JNI缓存、存储路径或AndroidBitmap函数指针；见REPORT结构表|
|26|0x6130|137|[`Java_com_alensw_jni_JniUtils_fuSocketPair`](ghidra-x86-final/00016130.c)|额外JNI导出|socketpair(AF_UNIX,SOCK_STREAM,0)写入数组；返回bool|
|27|0x61c0|146|[`Java_com_alensw_jni_JniUtils_fuGetFileSize`](ghidra-x86-final/000161c0.c)|文件|stat得到64位st_size|
|28|0x6260|130|[`Java_com_alensw_jni_JniUtils_fuGetFileTime`](ghidra-x86-final/00016260.c)|文件|stat得到32位st_mtime秒|
|29|0x62f0|162|[`Java_com_alensw_jni_JniUtils_fuGetAvailBytes`](ghidra-x86-final/000162f0.c)|文件|statfs的block_size * 64位available_blocks|
|30|0x63a0|26|[`Java_com_alensw_jni_JniUtils_fuCopyFD`](ghidra-x86-final/000163a0.c)|文件|从当前位置按8192字节read/write；累计正字节数才true|
|31|0x63c0|250|[`Java_com_alensw_jni_JniUtils_fuCopyFile`](ghidra-x86-final/000163c0.c)|额外JNI导出|open源O_RDONLY、目标O_WRONLY|O_CREAT；调用同一复制内核后close|
|32|0x64c0|88|[`Java_com_alensw_jni_JniUtils_fuHasNoMedia`](ghidra-x86-final/000164c0.c)|文件|access检查当前目录及祖先目录的.nomedia|
|33|0x6520|196|[`_Z18ff_lzw_decode_initP8LZWStatePKhii`](ghidra-x86-final/00016520.c)|LZW内核|GIF模式字典解码；另有mode==1增宽参数，未恢复TIFF模式|
|34|0x65f0|635|[`_Z13ff_lzw_decodeP8LZWStatePhi`](ghidra-x86-final/000165f0.c)|LZW内核|GIF模式字典解码；另有mode==1增宽参数，未恢复TIFF模式|
|35|0x6870|2654|[`_ZN8GifImage13FindNextFrameEv`](ghidra-x86-final/00016870.c)|GIF内部C++|GIF帧索引、子块、调色板、解码或释放；见REPORT GIF章节|
|36|0x72d0|179|[`_Z7gifInitv`](ghidra-x86-final/000172d0.c)|AndroidBitmap桥接|dlopen libjnigraphics.so并dlsym三个AndroidBitmap接口|
|37|0xb448|4|`s_getInfo`|全局数据|JNI缓存、存储路径或AndroidBitmap函数指针；见REPORT结构表|
|38|0xb444|4|`s_lockPixels`|全局数据|JNI缓存、存储路径或AndroidBitmap函数指针；见REPORT结构表|
|39|0xb440|4|`s_unlockPixels`|全局数据|JNI缓存、存储路径或AndroidBitmap函数指针；见REPORT结构表|
|40|0x7390|34|[`Java_com_alensw_jni_JniUtils_gifAllocBuffer`](ghidra-x86-final/00017390.c)|GIF|malloc(size)返回指针转jint|
|41|0x73c0|34|[`Java_com_alensw_jni_JniUtils_gifFreeBuffer`](ghidra-x86-final/000173c0.c)|GIF|free(pointer)|
|42|0x73f0|1052|[`Java_com_alensw_jni_JniUtils_gifOpenFD`](ghidra-x86-final/000173f0.c)|GIF|mmap只读私有映射；校验GIF87a/89a；建调色板和全部帧索引|
|43|0x7810|286|[`Java_com_alensw_jni_JniUtils_gifClose`](ghidra-x86-final/00017810.c)|GIF|munmap、释放LZW状态/全局及局部色表/帧数组、delete|
|44|0x7930|19|[`Java_com_alensw_jni_JniUtils_gifGetDuration`](ghidra-x86-final/00017930.c)|GIF|读取累计毫秒时长|
|45|0x7950|19|[`Java_com_alensw_jni_JniUtils_gifGetFrameCount`](ghidra-x86-final/00017950.c)|GIF|读取已索引帧数|
|46|0x7970|19|[`Java_com_alensw_jni_JniUtils_gifGetImageWidth`](ghidra-x86-final/00017970.c)|GIF|逻辑屏宽|
|47|0x7990|19|[`Java_com_alensw_jni_JniUtils_gifGetImageHeight`](ghidra-x86-final/00017990.c)|GIF|逻辑屏高|
|48|0x79b0|16|[`Java_com_alensw_jni_JniUtils_gifSetBkColor`](ghidra-x86-final/000179b0.c)|GIF|直接覆盖背景颜色字段|
|49|0x79c0|327|[`Java_com_alensw_jni_JniUtils_gifDecodeFrame`](ghidra-x86-final/000179c0.c)|GIF|LZW解码索引；短输出可补透明索引；返回帧延时ms|
|50|0x7b10|1333|[`Java_com_alensw_jni_JniUtils_gifDrawFrame`](ghidra-x86-final/00017b10.c)|GIF|AndroidBitmap_getInfo/lockPixels→合成→unlock；要求RGBA_8888|
|51|0x8050|1221|[`Java_com_alensw_jni_JniUtils_gifDrawFrame2`](ghidra-x86-final/00018050.c)|GIF|GetPrimitiveArrayCritical→同一合成逻辑→Release(mode0)|
|52|0x8520|45|[`_ZN7_JNIEnv9NewObjectEP7_jclassP10_jmethodIDz`](ghidra-x86-final/00018520.c)|JNI C++薄封装|按JNI函数表槽位转发；含varargs/V调用封装|
|53|0x8550|48|[`_ZN7_JNIEnv16CallObjectMethodEP8_jobjectP10_jmethodIDz`](ghidra-x86-final/00018550.c)|JNI C++薄封装|按JNI函数表槽位转发；含varargs/V调用封装|
|54|0x8580|429|[`Java_com_alensw_jni_JniUtils_init`](ghidra-x86-final/00018580.c)|初始化|缓存Integer/Double构造器、File.getPath；尾调gifInit|
|55|0xb45c|4|`g_cInteger`|全局数据|JNI缓存、存储路径或AndroidBitmap函数指针；见REPORT结构表|
|56|0xb458|4|`g_mIntegerInit`|全局数据|JNI缓存、存储路径或AndroidBitmap函数指针；见REPORT结构表|
|57|0xb454|4|`g_cDouble`|全局数据|JNI缓存、存储路径或AndroidBitmap函数指针；见REPORT结构表|
|58|0xb450|4|`g_mDoubleInit`|全局数据|JNI缓存、存储路径或AndroidBitmap函数指针；见REPORT结构表|
|59|0xb44c|4|`g_mFileGetPath`|全局数据|JNI缓存、存储路径或AndroidBitmap函数指针；见REPORT结构表|
|60|0x8730|491|[`_Z14AddSlashToPathPKcR7StringTIcE`](ghidra-x86-final/00018730.c)|路径辅助|从File.getPath获得UTF-8字节并追加末尾斜杠|
|61|0xb440|0|`_edata`|ELF链接边界|段/映像边界符号，不是可调用函数|
|62|0xb440|0|`__bss_start`|ELF链接边界|段/映像边界符号，不是可调用函数|
|63|0xb460|0|`_end`|ELF链接边界|段/映像边界符号，不是可调用函数|
