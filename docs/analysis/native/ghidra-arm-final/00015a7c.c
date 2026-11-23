/* Ghidra pseudocode; not original source. NewIntegerObject */

/* NewIntegerObject(_JNIEnv*, int) */

void * NewIntegerObject(void **arg0,int arg1)

{
  void *pvVar1;
  
  pvVar1 = _JNIEnv::NewObject(arg0,(void *)**(undefined4 **)(DAT_00015a98 + 0x15a84),
                              (void *)**(undefined4 **)(DAT_00015a9c + 0x15a8e),arg1);
  return pvVar1;
}


