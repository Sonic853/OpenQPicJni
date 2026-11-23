/* Ghidra pseudocode; not original source. socketpair */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int socketpair(int __domain,int __type,int __protocol,int *__fds)

{
  int iVar1;
  
  iVar1 = (*(code *)PTR_socketpair_00018fcc)(__domain);
  return iVar1;
}


