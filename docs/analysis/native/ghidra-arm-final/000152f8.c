/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifAllocBuffer */

int Java_com_alensw_jni_JniUtils_gifAllocBuffer(void **arg0,void *arg1,int arg2)

{
  void *pvVar1;
  
  pvVar1 = malloc(arg2);
  return (int)pvVar1;
}


