/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuGetAvailBytes */

longlong Java_com_alensw_jni_JniUtils_fuGetAvailBytes(void **arg0,void *arg1,void *arg2)

{
  char *__file;
  int iVar1;
  longlong lVar2;
  statfs sStack_70;
  
  __file = _JNIEnv::GetStringUTFChars(arg0,arg2,(void *)0x0);
  if (__file == (char *)0x0) {
    lVar2 = 0;
  }
  else {
    iVar1 = statfs(__file,&sStack_70);
    if (iVar1 != 0) {
      sStack_70.f_bsize = 0;
      sStack_70.f_ffree = 0;
      sStack_70.f_fsid.__val[0] = 0;
    }
    _JNIEnv::ReleaseStringUTFChars(arg0,arg2,__file);
    lVar2 = __muldi3(sStack_70.f_bsize,0,sStack_70.f_ffree,sStack_70.f_fsid.__val[0]);
  }
  return lVar2;
}


