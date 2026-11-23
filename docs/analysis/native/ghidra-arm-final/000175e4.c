/* Ghidra pseudocode; not original source. strcpy */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

char * strcpy(char *__dest,char *__src)

{
  char *pcVar1;
  
  pcVar1 = (char *)(*(socketpair + DAT_000175f0))(__dest);
  return pcVar1;
}


