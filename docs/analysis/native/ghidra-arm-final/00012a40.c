/* Ghidra pseudocode; not original source. access */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int access(char *__name,int __type)

{
  int iVar1;
  
  iVar1 = (*(code *)PTR_access_00018fc4)(__name);
  return iVar1;
}


