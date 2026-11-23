/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuGetFileTime */

int Java_com_alensw_jni_JniUtils_fuGetFileTime(void **arg0,void *arg1,void *arg2)

{
  char *__file;
  int iVar1;
  ulong uVar2;
  stat sStack_80;
  
  __file = _JNIEnv::GetStringUTFChars(arg0,arg2,(void *)0x0);
  uVar2 = 0;
  if (__file != (char *)0x0) {
    iVar1 = stat(__file,&sStack_80);
    if (iVar1 != 0) {
      sStack_80.__unused4 = 0;
    }
    _JNIEnv::ReleaseStringUTFChars(arg0,arg2,__file);
    uVar2 = sStack_80.__unused4;
  }
  return uVar2;
}


