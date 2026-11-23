/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifSetBkColor */

void Java_com_alensw_jni_JniUtils_gifSetBkColor(void **arg0,void *arg1,int arg2,int arg3)

{
  if (arg2 != 0) {
    *(int *)(arg2 + 0x18) = arg3;
  }
  return;
}


