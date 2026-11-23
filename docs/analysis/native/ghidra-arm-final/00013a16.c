/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifClose */

void Java_com_alensw_jni_JniUtils_exifClose(void **arg0,void *arg1,int arg2)

{
  if (arg2 != 0) {
    ExifParser::Close((void *)arg2);
    operator_delete((void *)arg2);
  }
  return;
}


