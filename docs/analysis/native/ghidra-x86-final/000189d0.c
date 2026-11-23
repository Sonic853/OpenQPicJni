/* Ghidra pseudocode; not original source. NewIntegerObject */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */
/* NewIntegerObject(_JNIEnv*, int) */

void * NewIntegerObject(void **arg0,int arg1)

{
  void *pvVar1;
  
  pvVar1 = _JNIEnv::NewObject(arg0,*(void **)PTR_g_cInteger_0001af64,
                              *(void **)PTR_g_mIntegerInit_0001af68,arg1);
  return pvVar1;
}


