/* Ghidra pseudocode; not original source. RemoveAll */

/* FileTypeMap::RemoveAll() */

void FileTypeMap::RemoveAll(void *arg0)

{
  void *pvVar1;
  int iVar2;
  void *pvVar3;
  
  iVar2 = 0;
  do {
    pvVar1 = *(void **)((int)arg0 + iVar2);
    while (pvVar1 != (void *)0x0) {
      pvVar3 = *(void **)((int)pvVar1 + 8);
      operator_delete(pvVar1);
      pvVar1 = pvVar3;
    }
    iVar2 = iVar2 + 4;
  } while (iVar2 != 0x400);
  memset(arg0,0,0x400);
  return;
}


