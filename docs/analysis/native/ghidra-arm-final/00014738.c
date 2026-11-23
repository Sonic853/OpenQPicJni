/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuHasNoMedia */

uchar Java_com_alensw_jni_JniUtils_fuHasNoMedia(void **arg0,void *arg1,void *arg2)

{
  uchar uVar1;
  void *arg2_00;
  
  arg2_00 = _JNIEnv::GetStringUTFChars(arg0,arg2,(void *)0x0);
  uVar1 = '\0';
  if (arg2_00 != (void *)0x0) {
    uVar1 = FUN_0001448c();
    _JNIEnv::ReleaseStringUTFChars(arg0,arg2,arg2_00);
  }
  return uVar1;
}


