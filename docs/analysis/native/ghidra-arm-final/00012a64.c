/* Ghidra pseudocode; not original source. statfs */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int statfs(char *__file,statfs *__buf)

{
  int iVar1;
  
  iVar1 = (*(code *)PTR_statfs_00018fd0)(__file);
  return iVar1;
}


