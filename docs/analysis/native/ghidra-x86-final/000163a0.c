/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuCopyFD */

uchar Java_com_alensw_jni_JniUtils_fuCopyFD(void **arg0,void *arg1,int arg2,int arg3)

{
  uchar uVar1;
  
  if ((arg2 != -1) && (arg3 != -1)) {
    uVar1 = FUN_00016060();
    return uVar1;
  }
  return '\0';
}


