/* Ghidra pseudocode; not original source. memcpy */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void * memcpy(void *__dest,void *__src,size_t __n)

{
  void *pvVar1;
  
  pvVar1 = (void *)(*(code *)PTR_memcpy_00018f90)(__dest);
  return pvVar1;
}


