/* Ghidra pseudocode; not original source. AddLast */

/* ExifDirectory::AddLast() */

void * ExifDirectory::AddLast(void *arg0)

{
  void *pvVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = *(int *)((int)arg0 + 4);
  iVar2 = *(int *)((int)arg0 + 8) + 1;
  if (iVar3 < iVar2) {
    iVar4 = *(int *)arg0;
    if (*(int *)arg0 < 1) {
      if (iVar3 < 0x100) {
        iVar4 = 0x100;
      }
      else {
        iVar4 = iVar3;
        if (0x2000 < iVar3) {
          iVar4 = 0x2000;
        }
      }
    }
    iVar5 = iVar3 + iVar4;
    if (iVar3 + iVar4 < iVar2) {
      iVar5 = iVar2;
    }
    pvVar1 = realloc(*(void **)((int)arg0 + 0xc),iVar5 << 4);
    *(void **)((int)arg0 + 0xc) = pvVar1;
    if (pvVar1 == (void *)0x0) {
      *(undefined4 *)((int)arg0 + 4) = 0;
      *(undefined4 *)((int)arg0 + 8) = 0;
      return (void *)0x0;
    }
    *(int *)((int)arg0 + 4) = iVar5;
  }
  iVar2 = *(int *)((int)arg0 + 8);
  *(int *)((int)arg0 + 8) = iVar2 + 1;
  return (void *)(*(int *)((int)arg0 + 0xc) + iVar2 * 0x10);
}


