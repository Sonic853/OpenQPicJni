/* Ghidra pseudocode; not original source. FindClass */

/* _JNIEnv::FindClass(char const*) */

void * _JNIEnv::FindClass(void **arg0,void *arg1)

{
  void *pvVar1;
  
  pvVar1 = (void *)(**(code **)((int)*arg0 + 0x18))();
  return pvVar1;
}


