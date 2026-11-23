/* Ghidra pseudocode; not original source. GetMethodID */

/* _JNIEnv::GetMethodID(_jclass*, char const*, char const*) */

void * _JNIEnv::GetMethodID(void **arg0,void *arg1,void *arg2,void *arg3)

{
  void *pvVar1;
  
  pvVar1 = (void *)(**(code **)((int)*arg0 + 0x84))();
  return pvVar1;
}


