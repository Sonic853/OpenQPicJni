/* Ghidra pseudocode; not original source. stat */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int stat(char *__file,stat *__buf)

{
  int iVar1;
  
  iVar1 = (*(code *)PTR_stat_00018fbc)(__file);
  return iVar1;
}


