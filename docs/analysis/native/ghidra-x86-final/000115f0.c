/* Ghidra pseudocode; not original source. stat */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int stat(char *__file,stat *__buf)

{
  int iVar1;
  
  iVar1 = (*(code *)PTR_stat_0001afcc)();
  return iVar1;
}


