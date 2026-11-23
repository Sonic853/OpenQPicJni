/* Ghidra pseudocode; not original source. calloc */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void * calloc(size_t __nmemb,size_t __size)

{
  void *pvVar1;
  
  pvVar1 = (void *)(*(__stack_chk_fail + DAT_00017500))(__nmemb);
  return pvVar1;
}


