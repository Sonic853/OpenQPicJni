/* Ghidra pseudocode; not original source. socketpair */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int socketpair(int __domain,int __type,int __protocol,int *__fds)

{
  int iVar1;
  
  iVar1 = (*(statfs + DAT_00017600))(__domain);
  return iVar1;
}


