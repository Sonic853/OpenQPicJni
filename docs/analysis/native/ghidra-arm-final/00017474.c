/* Ghidra pseudocode; not original source. realloc */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void * realloc(void *__ptr,size_t __size)

{
  void *pvVar1;
  
  pvVar1 = (void *)(*(lseek + DAT_00017480))(__ptr);
  return pvVar1;
}


