/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifSetBkColor */

void Java_com_alensw_jni_JniUtils_gifSetBkColor(void **arg0,void *arg1,int arg2,int arg3)

{
  if (arg2 != 0) {
    *(char *)(arg2 + 0x18) = (char)arg3;
    *(char *)(arg2 + 0x19) = (char)((uint)arg3 >> 8);
    *(char *)(arg2 + 0x1a) = (char)((uint)arg3 >> 0x10);
    *(char *)(arg2 + 0x1b) = (char)((uint)arg3 >> 0x18);
  }
  return;
}


