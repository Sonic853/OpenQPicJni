# JNI 接口逐项表

32 个 DEX 声明全部有两种 ABI 的名称匹配；另 2 个 JNI 导出未被此 DEX 声明。
行为说明来自独立 Ghidra 静态分析，不是 REA 的运行时绑定结论。
参数省略隐含 JNIEnv*/jclass；句柄均为原生32位指针转int。完整证据ID见 TSV。

|接口 / DEX描述符|分类 / 参数|行为 / 边界|x86 / ARM 静态来源|
|---|---|---|---|
|`init`<br>`(Ljava/lang/String;)I`|初始化<br>外部存储根路径|缓存Integer/Double构造器、File.getPath；尾调gifInit<br>**边界**：Java声明int但忽略结果；不应当作成功码|[0x8580](ghidra-x86-final/00018580.c) / [0x593d](ghidra-arm-final/0001593c.c)|
|`exifOpenFD`<br>`(IZ)I`|EXIF<br>fd, bool（所见函数体未使用bool）|JPEG SOF读取成功时返回ExifParser*转jint；否则0<br>**边界**：保存/恢复调用者fd位置；dup持有fd；不要求JPEG含EXIF|[0x38e0](ghidra-x86-final/000138e0.c) / [0x39b5](ghidra-arm-final/000139b4.c)|
|`exifClose`<br>`(I)V`|EXIF<br>ExifParser句柄|释放目录/APP1缓存、close副本fd、delete<br>**边界**：0为无操作；非0任意值并不安全|[0x3ac0](ghidra-x86-final/00013ac0.c) / [0x3a17](ghidra-arm-final/00013a16.c)|
|`exifGetInfo`<br>`(II)I`|EXIF<br>句柄, selector|1宽/2高/3分量数/4角度/10全景标记/11采样兼容标记<br>**边界**：空句柄和其他selector返回0；不是统一空实现|[0x3bb0](ghidra-x86-final/00013bb0.c) / [0x3a2d](ghidra-arm-final/00013a2c.c)|
|`exifGetThumbnail`<br>`(I)[B`|EXIF<br>句柄|从APP1缓存按JPEG缩略图偏移和长度复制byte[]<br>**边界**：无缩略图/失败返回null|[0x3c30](ghidra-x86-final/00013c30.c) / [0x3a81](ghidra-arm-final/00013a80.c)|
|`exifGetValue`<br>`(IIZ)Ljava/lang/Object;`|EXIF<br>句柄, tag, gps|Integer/Double/ASCII byte[]；GPS或IFD0→EXIF→IFD1查找<br>**边界**：找不到/不支持type7返回null；整型仅读第1元素|[0x3cb0](ghidra-x86-final/00013cb0.c) / [0x3ad5](ghidra-arm-final/00013ad4.c)|
|`exifGet3RealValue`<br>`(IIZ)[D`|EXIF<br>句柄, tag, gps|按+0,+8,+16读取三个实数到double[3]<br>**边界**：至少24字节；FLOAT也固定步长8；除0按0处理|[0x4120](ghidra-x86-final/00014120.c) / [0x3b7b](ghidra-arm-final/00013b7a.c)|
|`exifSetDegrees`<br>`(II)Z`|EXIF<br>句柄, degrees|90→6/180→3/270→8/其他→1；改Orientation或重建APP1写回<br>**边界**：不是像素旋转；(degrees+360)%360；返回写入是否满足长度|[0x46a0](ghidra-x86-final/000146a0.c) / [0x3c1d](ghidra-arm-final/00013c1c.c)|
|`exifSaveTo`<br>`(II)Z`|EXIF<br>源EXIF句柄, 目标JPEG解析句柄|源方向置1、移除源缩略图引用、重建后写入目标fd<br>**边界**：第二int不是裸fd；不调用像素编码|[0x4940](ghidra-x86-final/00014940.c) / [0x3ce9](ghidra-arm-final/00013ce8.c)|
|`fsCreateScanner`<br>`(Ljava/lang/reflect/Method;)I`|扫描<br>反射Method|FromReflectedMethod缓存jmethodID；返回0x408字节扫描器指针<br>**边界**：回调由Java侧约束为(CIJLjava/lang/String;)V|[0x4aa0](ghidra-x86-final/00014aa0.c) / [0x3de7](ghidra-arm-final/00013de6.c)|
|`fsDestroyScanner`<br>`(I)V`|扫描<br>扫描器句柄|释放256桶链表及扫描器<br>**边界**：0为无操作；不能与正在扫描并发销毁|[0x4b50](ghidra-x86-final/00014b50.c) / [0x3e13](ghidra-arm-final/00013e12.c)|
|`fsInitExtensions`<br>`(ILjava/lang/String;)V`|扫描<br>扫描器, /Ijpg/Vmp4配置|清空旧表；I/V类型+最多4字节OR0x20键；重复项首项胜<br>**边界**：ASCII两ABI一致；高位字节存在char符号差异|[0x4c30](ghidra-x86-final/00014c30.c) / [0x3e29](ghidra-arm-final/00013e28.c)|
|`fsCancelScan`<br>`(IZ)V`|扫描<br>扫描器, cancel|只写扫描器首字节<br>**边界**：不主动中断IO、不自动复位；非原子同步协议|[0x4ec0](ghidra-x86-final/00014ec0.c) / [0x3f09](ghidra-arm-final/00013f08.c)|
|`fsScanFolders`<br>`(ILjava/lang/Object;I)I`|扫描<br>扫描器, File派生回调对象, flags|同步枚举直接子目录并回调D；返回目录回调数<br>**边界**：-1句柄/-2路径/-3opendir/-4分配或JNI回调失败；不检查取消|[0x4ed0](ghidra-x86-final/00014ed0.c) / [0x3fab](ghidra-arm-final/00013faa.c)|
|`fsScanPictures`<br>`(ILjava/lang/Object;I)I`|扫描<br>扫描器, File派生回调对象, flags|同步枚举媒体；flags&1同时回调子目录D；返回媒体数<br>**边界**：-1句柄/-2路径/-3.nomedia/-4opendir/-5取消或回调失败/-6无结果条件|[0x5400](ghidra-x86-final/00015400.c) / [0x4111](ghidra-arm-final/00014110.c)|
|`fuCopyFD`<br>`(II)Z`|文件<br>源fd, 目标fd|从当前位置按8192字节read/write；累计正字节数才true<br>**边界**：空文件false；短写不重试；读错误发生在已复制后仍可能true；不close|[0x63a0](ghidra-x86-final/000163a0.c) / [0x46a7](ghidra-arm-final/000146a6.c)|
|`fuGetFileSize`<br>`(Ljava/lang/String;)J`|文件<br>路径|stat得到64位st_size<br>**边界**：失败返回0，和空文件不可区分|[0x61c0](ghidra-x86-final/000161c0.c) / [0x45e5](ghidra-arm-final/000145e4.c)|
|`fuGetFileTime`<br>`(Ljava/lang/String;)I`|文件<br>路径|stat得到32位st_mtime秒<br>**边界**：失败返回0；不是Java毫秒|[0x6260](ghidra-x86-final/00016260.c) / [0x4625](ghidra-arm-final/00014624.c)|
|`fuGetAvailBytes`<br>`(Ljava/lang/String;)J`|文件<br>路径|statfs的block_size * 64位available_blocks<br>**边界**：失败返回0；Ghidra通用statfs成员名错误，需按偏移解释|[0x62f0](ghidra-x86-final/000162f0.c) / [0x465b](ghidra-arm-final/0001465a.c)|
|`fuHasNoMedia`<br>`(Ljava/lang/String;)Z`|文件<br>目录或文件路径|access检查当前目录及祖先目录的.nomedia<br>**边界**：仅检查存在；不读内容；固定栈缓冲区约束|[0x64c0](ghidra-x86-final/000164c0.c) / [0x4739](ghidra-arm-final/00014738.c)|
|`fuSocketPair`<br>`未声明（参数类型仅静态推断）`|额外JNI导出<br>int[2]（从JNI槽位推断）|socketpair(AF_UNIX,SOCK_STREAM,0)写入数组；返回bool<br>**边界**：DEX未声明；不能宣称Java可直接调用；([I)Z为推断|[0x6130](ghidra-x86-final/00016130.c) / [0x45a1](ghidra-arm-final/000145a0.c)|
|`fuCopyFile`<br>`未声明（参数类型仅静态推断）`|额外JNI导出<br>源路径, 目标路径（推断）|open 源 `O_RDONLY`，目标 `O_WRONLY` 加 `O_CREAT`；调用同一复制内核后 close<br>**边界**：DEX未声明；目标未见O_TRUNC；创建mode参数未明确，勿直接照抄|[0x63c0](ghidra-x86-final/000163c0.c) / [0x46bd](ghidra-arm-final/000146bc.c)|
|`gifAllocBuffer`<br>`(I)I`|GIF<br>容量字节数|malloc(size)返回指针转jint<br>**边界**：索引缓冲区，不是ARGB像素数组；失败0|[0x7390](ghidra-x86-final/00017390.c) / [0x52f9](ghidra-arm-final/000152f8.c)|
|`gifFreeBuffer`<br>`(I)V`|GIF<br>缓冲区句柄|free(pointer)<br>**边界**：0安全；所有权由Java调用者维护|[0x73c0](ghidra-x86-final/000173c0.c) / [0x5303](ghidra-arm-final/00015302.c)|
|`gifOpenFD`<br>`(IZ)I`|GIF<br>fd, bitmap颜色通道模式|mmap只读私有映射；校验GIF87a/89a；建调色板和全部帧索引<br>**边界**：恢复fd位置；无frame返回0；bool不是取消/只读标记|[0x73f0](ghidra-x86-final/000173f0.c) / [0x5671](ghidra-arm-final/00015670.c)|
|`gifClose`<br>`(I)V`|GIF<br>GIF句柄|munmap、释放LZW状态/全局及局部色表/帧数组、delete<br>**边界**：不释放调用者gifAllocBuffer得到的两个索引缓冲|[0x7810](ghidra-x86-final/00017810.c) / [0x58d5](ghidra-arm-final/000158d4.c)|
|`gifGetDuration`<br>`(I)I`|GIF<br>GIF句柄|读取累计毫秒时长<br>**边界**：空句柄0；按所有GCE帧延时之和，不处理网络或播放计时|[0x7930](ghidra-x86-final/00017930.c) / [0x530d](ghidra-arm-final/0001530c.c)|
|`gifGetFrameCount`<br>`(I)I`|GIF<br>GIF句柄|读取已索引帧数<br>**边界**：空句柄0|[0x7950](ghidra-x86-final/00017950.c) / [0x532d](ghidra-arm-final/0001532c.c)|
|`gifGetImageWidth`<br>`(I)I`|GIF<br>GIF句柄|逻辑屏宽<br>**边界**：空句柄0|[0x7970](ghidra-x86-final/00017970.c) / [0x533d](ghidra-arm-final/0001533c.c)|
|`gifGetImageHeight`<br>`(I)I`|GIF<br>GIF句柄|逻辑屏高<br>**边界**：空句柄0|[0x7990](ghidra-x86-final/00017990.c) / [0x535d](ghidra-arm-final/0001535c.c)|
|`gifSetBkColor`<br>`(II)V`|GIF<br>GIF句柄, 32位颜色|直接覆盖背景颜色字段<br>**边界**：无颜色通道转换/alpha混合|[0x79b0](ghidra-x86-final/000179b0.c) / [0x537d](ghidra-arm-final/0001537c.c)|
|`gifDecodeFrame`<br>`(III)I`|GIF<br>GIF句柄, 0基帧号, 索引buffer指针|LZW解码索引；短输出可补透明索引；返回帧延时ms<br>**边界**：参数非法0；返回非0不等于已成功解码完整像素|[0x79c0](ghidra-x86-final/000179c0.c) / [0x5393](ghidra-arm-final/00015392.c)|
|`gifDrawFrame`<br>`(IIILandroid/graphics/Bitmap;)Z`|GIF<br>GIF句柄, 帧号, 索引buffer, Bitmap|AndroidBitmap_getInfo/lockPixels→合成→unlock；要求RGBA_8888<br>**边界**：状态画布/透明/交错/2幂采样；不是完整无状态GIF渲染|[0x7b10](ghidra-x86-final/00017b10.c) / [0x53e5](ghidra-arm-final/000153e4.c)|
|`gifDrawFrame2`<br>`(III[II)Z`|GIF<br>GIF句柄, 帧号, 索引buffer, int[], sample|GetPrimitiveArrayCritical→同一合成逻辑→Release(mode0)<br>**边界**：无数组长度验证；sample为降采样倍率而非stride；实际依赖2幂约定|[0x8050](ghidra-x86-final/00018050.c) / [0x54b9](ghidra-arm-final/000154b8.c)|
