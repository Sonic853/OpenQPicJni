/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifFreeBuffer */

void Java_com_alensw_jni_JniUtils_gifFreeBuffer(void **arg0,void *arg1,int arg2)

{
  free((void *)arg2);
  return;
}


