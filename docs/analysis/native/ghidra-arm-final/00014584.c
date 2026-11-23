/* Ghidra pseudocode; not original source. GetStringUTFChars */

/* _JNIEnv::GetStringUTFChars(_jstring*, unsigned char*) */

void * _JNIEnv::GetStringUTFChars(void **arg0,void *arg1,void *arg2)

{
  void *pvVar1;
  
  pvVar1 = (void *)(**(code **)((int)*arg0 + 0x2a4))();
  return pvVar1;
}


