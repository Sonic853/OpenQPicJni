/* Ghidra pseudocode; not original source. stat */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int stat(char *__file,stat *__buf)

{
  int iVar1;
  
  iVar1 = (*(closedir + DAT_000175c0))(__file);
  return iVar1;
}


