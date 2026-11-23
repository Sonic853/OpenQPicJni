/* Ghidra pseudocode; not original source. munmap */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int munmap(void *__addr,size_t __len)

{
  int iVar1;
  
  iVar1 = (*(mmap + DAT_00017650))(__addr);
  return iVar1;
}


