/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifGetImageWidth */

int Java_com_alensw_jni_JniUtils_gifGetImageWidth(void **arg0,void *arg1,int arg2)

{
  int iVar1;
  
  if (arg2 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = *(int *)(arg2 + 0xc);
  }
  return iVar1;
}


