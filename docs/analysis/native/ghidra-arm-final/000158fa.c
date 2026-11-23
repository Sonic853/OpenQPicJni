/* Ghidra pseudocode; not original source. NewObject */

/* _JNIEnv::NewObject(_jclass*, _jmethodID*, ...) */

void * _JNIEnv::NewObject(void **arg0,void *arg1,void *arg2,...)

{
  void *pvVar1;
  undefined4 in_r3;
  undefined4 uStack_4;
  
  uStack_4 = in_r3;
  pvVar1 = (void *)(**(code **)((int)*arg0 + 0x74))(arg0,arg1,arg2,&uStack_4,arg0,&uStack_4);
  return pvVar1;
}


