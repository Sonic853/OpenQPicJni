/* Ghidra pseudocode; not original source. malloc */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void * malloc(size_t __size)

{
  void *pvVar1;
  
  pvVar1 = (void *)(*(dup + DAT_00017520))(__size);
  return pvVar1;
}


