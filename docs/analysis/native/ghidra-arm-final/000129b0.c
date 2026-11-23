/* Ghidra pseudocode; not original source. operator.new */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void * operator_new(uint param_1)

{
  void *pvVar1;
  
  pvVar1 = (void *)(*(code *)PTR_operator_new_00018f94)(param_1);
  return pvVar1;
}


