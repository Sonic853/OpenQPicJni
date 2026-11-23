/* Ghidra pseudocode; not original source. opendir */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

DIR * opendir(char *__name)

{
  DIR *pDVar1;
  
  pDVar1 = (DIR *)(*(readdir + DAT_000175a0))(__name);
  return pDVar1;
}


