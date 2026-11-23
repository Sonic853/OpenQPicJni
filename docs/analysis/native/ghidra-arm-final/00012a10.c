/* Ghidra pseudocode; not original source. opendir */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

DIR * opendir(char *__name)

{
  DIR *pDVar1;
  
  pDVar1 = (DIR *)(*(code *)PTR_opendir_00018fb4)(__name);
  return pDVar1;
}


