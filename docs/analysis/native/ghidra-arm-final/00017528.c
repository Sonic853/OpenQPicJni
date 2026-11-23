/* Ghidra pseudocode; not original source. dup */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int dup(int __fd)

{
  int iVar1;
  
  iVar1 = (*(__floatsidf + DAT_00017530))(__fd);
  return iVar1;
}


