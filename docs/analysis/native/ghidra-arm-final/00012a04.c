/* Ghidra pseudocode; not original source. strlen */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

size_t strlen(char *__s)

{
  size_t sVar1;
  
  sVar1 = (*(code *)PTR_strlen_00018fb0)(__s);
  return sVar1;
}


