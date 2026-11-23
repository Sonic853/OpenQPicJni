/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuCopyFD */

uchar Java_com_alensw_jni_JniUtils_fuCopyFD(void **arg0,void *arg1,int arg2,int arg3)

{
  uchar uVar1;
  
  uVar1 = '\0';
  if ((arg2 != -1) && (arg3 != -1)) {
    uVar1 = FUN_00014428(arg2,arg3,arg2,arg3,arg3);
  }
  return uVar1;
}


