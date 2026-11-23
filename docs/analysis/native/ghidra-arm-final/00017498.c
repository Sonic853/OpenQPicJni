/* Ghidra pseudocode; not original source. read */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

ssize_t read(int __fd,void *__buf,size_t __nbytes)

{
  ssize_t sVar1;
  
  sVar1 = (*(free + DAT_000174a0))(__fd);
  return sVar1;
}


