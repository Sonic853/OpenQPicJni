/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuGetFileSize */

longlong Java_com_alensw_jni_JniUtils_fuGetFileSize(void **arg0,void *arg1,void *arg2)

{
  char *__file;
  int iVar1;
  stat sStack_80;
  
  __file = _JNIEnv::GetStringUTFChars(arg0,arg2,(void *)0x0);
  if (__file == (char *)0x0) {
    sStack_80.st_blksize = 0;
    sStack_80.st_blocks = 0;
  }
  else {
    iVar1 = stat(__file,&sStack_80);
    if (iVar1 != 0) {
      sStack_80.st_blksize = 0;
      sStack_80.st_blocks = 0;
    }
    _JNIEnv::ReleaseStringUTFChars(arg0,arg2,__file);
  }
  return CONCAT44(sStack_80.st_blocks,sStack_80.st_blksize);
}


