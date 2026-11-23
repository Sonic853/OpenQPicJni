/* Ghidra pseudocode; not original source. CallVoidMethod */

/* _JNIEnv::CallVoidMethod(_jobject*, _jmethodID*, ...) */

void _JNIEnv::CallVoidMethod(void **arg0,void *arg1,void *arg2,...)

{
  (**(code **)((int)*arg0 + 0xf8))(arg0,arg1,arg2,&stack0x00000010);
  return;
}


