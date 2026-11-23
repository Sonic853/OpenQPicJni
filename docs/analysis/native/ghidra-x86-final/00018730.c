/* Ghidra pseudocode; not original source. AddSlashToPath */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */
/* AddSlashToPath(char const*, StringT<char>&) */

int AddSlashToPath(void *arg0,void *arg1)

{
  void *pvVar1;
  int iVar2;
  size_t __size;
  size_t sVar3;
  size_t sVar4;
  int iVar5;
  int iVar6;
  
  iVar5 = *(int *)((int)arg1 + 4);
  if (iVar5 < 0x3fd) {
    iVar2 = *(int *)arg1;
    if (((*(int *)arg1 < 1) && (iVar2 = 0x100, 0xff < iVar5)) && (iVar2 = 0x2000, iVar5 < 0x2001)) {
      iVar2 = iVar5;
    }
    sVar4 = 0x3fd;
    if (0x3fc < iVar5 + iVar2) {
      sVar4 = iVar5 + iVar2;
    }
    pvVar1 = realloc(*(void **)((int)arg1 + 0xc),sVar4);
    *(void **)((int)arg1 + 0xc) = pvVar1;
    if (pvVar1 != (void *)0x0) {
      *(size_t *)((int)arg1 + 4) = sVar4;
      goto LAB_0001878b;
    }
LAB_000188c0:
    *(undefined4 *)((int)arg1 + 4) = 0;
    iVar6 = 0;
    *(undefined4 *)((int)arg1 + 8) = 0;
  }
  else {
LAB_0001878b:
    if ((arg0 != (void *)0x0) && (*(char *)arg0 != '\0')) {
      sVar4 = 0;
      do {
        sVar3 = sVar4;
        sVar4 = sVar3 + 1;
      } while (*(char *)((int)arg0 + sVar4) != '\0');
      iVar2 = *(int *)((int)arg1 + 8);
      iVar5 = *(int *)((int)arg1 + 4);
      sVar3 = sVar3 + 2 + iVar2;
      if (iVar5 < (int)sVar3) {
        iVar2 = *(int *)arg1;
        if (((*(int *)arg1 < 1) && (iVar2 = 0x100, 0xff < iVar5)) &&
           (iVar2 = 0x2000, iVar5 < 0x2001)) {
          iVar2 = iVar5;
        }
        __size = iVar2 + iVar5;
        if (iVar2 + iVar5 < (int)sVar3) {
          __size = sVar3;
        }
        pvVar1 = realloc(*(void **)((int)arg1 + 0xc),__size);
        *(void **)((int)arg1 + 0xc) = pvVar1;
        if (pvVar1 == (void *)0x0) goto LAB_000188c0;
        *(size_t *)((int)arg1 + 4) = __size;
        iVar2 = *(int *)((int)arg1 + 8);
      }
      else {
        pvVar1 = *(void **)((int)arg1 + 0xc);
      }
      memcpy((void *)(iVar2 + (int)pvVar1),arg0,sVar4);
      iVar5 = sVar4 + *(int *)((int)arg1 + 8);
      *(int *)((int)arg1 + 8) = iVar5;
      *(undefined1 *)(*(int *)((int)arg1 + 0xc) + iVar5) = 0;
    }
    iVar5 = *(int *)((int)arg1 + 8);
    if (iVar5 < 1) {
      return iVar5;
    }
    pvVar1 = *(void **)((int)arg1 + 0xc);
    if (*(char *)((int)pvVar1 + iVar5 + -1) == '/') {
      return iVar5;
    }
    iVar2 = *(int *)((int)arg1 + 4);
    sVar4 = iVar5 + 2;
    iVar6 = iVar5 + 1;
    if (iVar2 < (int)sVar4) {
      iVar5 = *(int *)arg1;
      if (((*(int *)arg1 < 1) && (iVar5 = 0x100, 0xff < iVar2)) && (iVar5 = 0x2000, iVar2 < 0x2001))
      {
        iVar5 = iVar2;
      }
      sVar3 = iVar2 + iVar5;
      if (iVar2 + iVar5 < (int)sVar4) {
        sVar3 = sVar4;
      }
      pvVar1 = realloc(pvVar1,sVar3);
      *(void **)((int)arg1 + 0xc) = pvVar1;
      if (pvVar1 == (void *)0x0) goto LAB_000188c0;
      *(size_t *)((int)arg1 + 4) = sVar3;
      iVar5 = *(int *)((int)arg1 + 8);
    }
    *(undefined1 *)((int)pvVar1 + iVar5) = 0x2f;
    iVar5 = *(int *)((int)arg1 + 8);
    *(int *)((int)arg1 + 8) = iVar5 + 1;
    *(undefined1 *)(*(int *)((int)arg1 + 0xc) + 1 + iVar5) = 0;
  }
  return iVar6;
}


