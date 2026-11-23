/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuCopyFile */

undefined4
Java_com_alensw_jni_JniUtils_fuCopyFile
          (void **param_1,undefined4 param_2,void *param_3,void *param_4)

{
  char *__file;
  char *__file_00;
  int __fd;
  int __fd_00;
  undefined4 uVar1;
  
  __file = _JNIEnv::GetStringUTFChars(param_1,param_3,(void *)0x0);
  __file_00 = _JNIEnv::GetStringUTFChars(param_1,param_4,(void *)0x0);
  __fd = open(__file,0);
  __fd_00 = open(__file_00,0x41);
  _JNIEnv::ReleaseStringUTFChars(param_1,param_3,__file);
  _JNIEnv::ReleaseStringUTFChars(param_1,param_4,__file_00);
  if (__fd == -1) {
    uVar1 = 0;
    if (__fd_00 == -1) {
      return 0;
    }
  }
  else {
    if (__fd_00 == -1) {
      uVar1 = 0;
      goto LAB_0001472c;
    }
    uVar1 = FUN_00014428(__fd,__fd_00);
  }
  close(__fd_00);
  if (__fd == -1) {
    return uVar1;
  }
LAB_0001472c:
  close(__fd);
  return uVar1;
}


