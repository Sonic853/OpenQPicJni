/* Ghidra pseudocode; not original source. close */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int close(int __fd)

{
  int iVar1;
  
  iVar1 = (*(memcpy + DAT_000174d0))(__fd);
  return iVar1;
}


