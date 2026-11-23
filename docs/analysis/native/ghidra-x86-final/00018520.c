/* Ghidra pseudocode; not original source. NewObject */

/* _JNIEnv::NewObject(_jclass*, _jmethodID*, ...) */

void * _JNIEnv::NewObject(void **arg0,void *arg1,void *arg2,...)

{
  void *pvVar1;
  
  pvVar1 = (void *)(**(code **)((int)*arg0 + 0x74))(arg0,arg1,arg2,&stack0x00000010);
  return pvVar1;
}


