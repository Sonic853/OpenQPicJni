/* Ghidra pseudocode; not original source. memset */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void * memset(void *__s,int __c,size_t __n)

{
  void *pvVar1;
  
  pvVar1 = (void *)(*(strlen + DAT_00017580))(__s);
  return pvVar1;
}


