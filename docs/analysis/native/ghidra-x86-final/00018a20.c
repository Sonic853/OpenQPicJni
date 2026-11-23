/* Ghidra pseudocode; not original source. NewDoubleObject */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */
/* NewDoubleObject(_JNIEnv*, double) */

void * NewDoubleObject(void **arg0,double arg1)

{
  void *pvVar1;
  
  pvVar1 = _JNIEnv::NewObject(arg0,*(void **)PTR_g_cDouble_0001af6c,
                              *(void **)PTR_g_mDoubleInit_0001af70,arg1);
  return pvVar1;
}


