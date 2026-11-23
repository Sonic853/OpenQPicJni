/* Ghidra pseudocode; not original source. closedir */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int closedir(DIR *__dirp)

{
  int iVar1;
  
  iVar1 = (*(access + DAT_000175d0))(__dirp);
  return iVar1;
}


