/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifFreeBuffer */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

void Java_com_alensw_jni_JniUtils_gifFreeBuffer(void **arg0,void *arg1,int arg2)

{
  free((void *)arg2);
  return;
}


