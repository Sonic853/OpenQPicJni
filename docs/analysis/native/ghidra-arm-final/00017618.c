/* Ghidra pseudocode; not original source. open */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int open(char *__file,int __oflag,...)

{
  int iVar1;
  
  iVar1 = (*(dlopen + DAT_00017620))(__file);
  return iVar1;
}


