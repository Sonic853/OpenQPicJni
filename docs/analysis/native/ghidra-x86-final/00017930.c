/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifGetDuration */

int Java_com_alensw_jni_JniUtils_gifGetDuration(void **arg0,void *arg1,int arg2)

{
  if (arg2 != 0) {
    return *(int *)(arg2 + 0x14);
  }
  return 0;
}


