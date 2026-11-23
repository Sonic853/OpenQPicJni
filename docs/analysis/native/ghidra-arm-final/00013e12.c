/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fsDestroyScanner */

void Java_com_alensw_jni_JniUtils_fsDestroyScanner(void **arg0,void *arg1,int arg2)

{
  if (arg2 != 0) {
    FileTypeMap::RemoveAll((void *)(arg2 + 8));
    operator_delete((void *)arg2);
  }
  return;
}


