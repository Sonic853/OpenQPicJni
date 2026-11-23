/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifSaveTo */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

uchar Java_com_alensw_jni_JniUtils_exifSaveTo(void **arg0,void *arg1,int arg2,int arg3)

{
  uint __n;
  void *__buf;
  int __fd;
  uchar uVar1;
  int arg2_00;
  ssize_t sVar2;
  uint uVar3;
  __off_t _Var4;
  int __offset;
  undefined1 local_20;
  undefined1 local_1f;
  undefined1 local_1e;
  undefined1 local_1d;
  undefined4 uStack_14;
  
  uStack_14 = 0x14949;
  if ((arg2 != 0) && (arg3 != 0)) {
    *(undefined4 *)(arg2 + 0x14) = 1;
    *(undefined4 *)(arg2 + 0x1c) = 0;
    *(undefined4 *)(arg2 + 0x20) = 0;
    ExifParser::RebuildExif((void *)arg2);
    __n = *(uint *)(arg2 + 0x28);
    uVar3 = *(uint *)(arg3 + 0x28);
    __buf = *(void **)(arg2 + 0x2c);
    arg2_00 = 0;
    if (uVar3 < __n) {
      arg2_00 = __n - uVar3;
      if (uVar3 == 0) {
        arg2_00 = (__n - uVar3) + 4;
      }
    }
    __fd = *(int *)arg3;
    if (((__fd != -1) && (__buf != (void *)0x0)) && (__n != 0)) {
      __offset = 2;
      if (4 < *(uint *)(arg3 + 0x24)) {
        __offset = *(uint *)(arg3 + 0x24) - 4;
      }
      if (arg2_00 < 1) {
        _Var4 = lseek(__fd,__offset,0);
        if (__offset != _Var4) {
          return '\0';
        }
      }
      else {
        uVar1 = ExifParser::GrowFile(__fd,__offset,arg2_00);
        if (uVar1 == '\0') {
          return '\0';
        }
      }
      local_1d = (undefined1)(__n + 2);
      local_1e = (undefined1)(__n + 2 >> 8);
      local_20 = 0xff;
      local_1f = 0xe1;
      sVar2 = write(__fd,&local_20,4);
      if (sVar2 == 4) {
        uVar3 = write(__fd,__buf,__n);
        return __n == uVar3;
      }
    }
  }
  return '\0';
}


