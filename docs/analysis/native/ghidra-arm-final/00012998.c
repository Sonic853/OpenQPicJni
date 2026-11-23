/* Ghidra pseudocode; not original source. close */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int close(int __fd)

{
  int iVar1;
  
  iVar1 = (*(code *)PTR_close_00018f8c)(__fd);
  return iVar1;
}


