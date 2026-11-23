/* Ghidra pseudocode; not original source. closedir */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int closedir(DIR *__dirp)

{
  int iVar1;
  
  iVar1 = (*(code *)PTR_closedir_00018fc0)(__dirp);
  return iVar1;
}


