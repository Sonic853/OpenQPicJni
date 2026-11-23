/* Ghidra pseudocode; not original source. NewDoubleObject */

/* NewDoubleObject(_JNIEnv*, double) */

void * NewDoubleObject(void **arg0,double arg1)

{
  void *pvVar1;
  
  pvVar1 = _JNIEnv::NewObject(arg0,(void *)**(undefined4 **)(DAT_00015ac0 + 0x15aac),
                              (void *)**(undefined4 **)(DAT_00015ac4 + 0x15ab4),SUB84(arg1,0));
  return pvVar1;
}


