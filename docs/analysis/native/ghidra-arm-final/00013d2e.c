/* Ghidra pseudocode; not original source. CallVoidMethod */

/* _JNIEnv::CallVoidMethod(_jobject*, _jmethodID*, ...) */

void _JNIEnv::CallVoidMethod(void **arg0,void *arg1,void *arg2,...)

{
  undefined4 in_r3;
  undefined4 uStack_4;
  
  uStack_4 = in_r3;
  (**(code **)((int)*arg0 + 0xf8))(arg0,arg1,arg2,&uStack_4,arg0,&uStack_4);
  return;
}


