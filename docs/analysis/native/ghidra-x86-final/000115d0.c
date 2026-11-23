/* Ghidra pseudocode; not original source. opendir */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

DIR * opendir(char *__name)

{
  DIR *pDVar1;
  
  pDVar1 = (DIR *)(*(code *)PTR_opendir_0001afc4)();
  return pDVar1;
}


