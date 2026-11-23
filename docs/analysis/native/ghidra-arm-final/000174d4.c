/* Ghidra pseudocode; not original source. memcpy */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void * memcpy(void *__dest,void *__src,size_t __n)

{
  void *pvVar1;
  
  pvVar1 = (void *)(*(operator_new + DAT_000174e0))(__dest);
  return pvVar1;
}


