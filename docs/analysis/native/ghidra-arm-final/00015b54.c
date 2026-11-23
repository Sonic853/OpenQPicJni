/* Ghidra pseudocode; not original source. AddSlashToPath */

/* AddSlashToPath(char const*, StringT<char>&) */

int AddSlashToPath(void *arg0,void *arg1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = ArrayT<char>::GrowBuffer(arg1,DAT_00015ba4);
  if ((iVar1 != 0) && (iVar1 = StringT<char>::Add(arg1,arg0,-1), iVar1 != 0)) {
    iVar1 = *(int *)((int)arg1 + 8);
    if (iVar1 < 1) {
      return iVar1;
    }
    if (*(char *)(*(int *)((int)arg1 + 0xc) + iVar1 + -1) == '/') {
      return iVar1;
    }
    iVar2 = StringT<char>::Add(arg1,(char *)(DAT_00015ba8 + 0x15b96),-1);
    if (iVar2 != 0) {
      return iVar1 + 1;
    }
  }
  return 0;
}


