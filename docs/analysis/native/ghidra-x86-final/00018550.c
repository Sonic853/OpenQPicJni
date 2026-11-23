/* Ghidra pseudocode; not original source. CallObjectMethod */

/* _JNIEnv::CallObjectMethod(_jobject*, _jmethodID*, ...) */

void * _JNIEnv::CallObjectMethod(void **arg0,void *arg1,void *arg2,...)

{
  void *pvVar1;
  
  pvVar1 = (void *)(**(code **)((int)*arg0 + 0x8c))(arg0,arg1,arg2,&stack0x00000010);
  return pvVar1;
}


