/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fsCancelScan */

void Java_com_alensw_jni_JniUtils_fsCancelScan(void **arg0,void *arg1,int arg2,uchar arg3)

{
  if (arg2 != 0) {
    *(uchar *)arg2 = arg3;
  }
  return;
}


