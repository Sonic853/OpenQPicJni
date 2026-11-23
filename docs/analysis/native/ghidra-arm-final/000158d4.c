/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifClose */

void Java_com_alensw_jni_JniUtils_gifClose(void **arg0,void *arg1,int arg2)

{
  if (arg2 != 0) {
    GifImage::Close((void *)arg2);
    ArrayT<GifImage::Frame>::RemoveAll((void *)(arg2 + 0x29));
    operator_delete((void *)arg2);
  }
  return;
}


