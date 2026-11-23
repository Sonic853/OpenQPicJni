/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifSaveTo */

uchar Java_com_alensw_jni_JniUtils_exifSaveTo(void **arg0,void *arg1,int arg2,int arg3)

{
  uchar uVar1;
  uint uVar2;
  uint arg3_00;
  int arg4;
  
  if (arg2 == 0) {
    uVar1 = '\0';
  }
  else if (arg3 == 0) {
    uVar1 = '\0';
  }
  else {
    *(undefined4 *)(arg2 + 0x14) = 1;
    *(undefined4 *)(arg2 + 0x1c) = 0;
    *(undefined4 *)(arg2 + 0x20) = 0;
    ExifParser::RebuildExif((void *)arg2);
    arg3_00 = *(uint *)(arg2 + 0x28);
    uVar2 = *(uint *)(arg3 + 0x28);
    arg4 = 0;
    if ((uVar2 < arg3_00) && (arg4 = arg3_00 - uVar2, uVar2 == 0)) {
      arg4 = arg4 + 4;
    }
    uVar1 = ExifParser::SaveExif
                      (*(int *)arg3,*(int *)(arg3 + 0x24),*(void **)(arg2 + 0x2c),arg3_00,arg4);
  }
  return uVar1;
}


