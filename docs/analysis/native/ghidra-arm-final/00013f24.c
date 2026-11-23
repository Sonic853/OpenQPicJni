/* Ghidra pseudocode; not original source. Add */

/* StringT<char>::Add(char const*, int) */

undefined4 __thiscall StringT<char>::Add(StringT<char> *this,char *param_1,int param_2)

{
  char cVar1;
  void *pvVar2;
  size_t sVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  size_t __size;
  
  if (param_2 == -1) {
    pcVar4 = param_1;
    if (param_1 == (char *)0x0) {
      return 1;
    }
    do {
      param_2 = (int)pcVar4 - (int)param_1;
      cVar1 = *pcVar4;
      pcVar4 = pcVar4 + 1;
    } while (cVar1 != '\0');
  }
  if (param_2 != 0) {
    iVar5 = *(int *)(this + 4);
    sVar3 = param_2 + *(int *)(this + 8) + 1;
    if (iVar5 < (int)sVar3) {
      iVar6 = *(int *)this;
      if (*(int *)this < 1) {
        if (iVar5 < 0x100) {
          iVar6 = 0x100;
        }
        else {
          iVar6 = iVar5;
          if (0x2000 < iVar5) {
            iVar6 = 0x2000;
          }
        }
      }
      __size = iVar5 + iVar6;
      if (iVar5 + iVar6 < (int)sVar3) {
        __size = sVar3;
      }
      pvVar2 = realloc(*(void **)(this + 0xc),__size);
      *(void **)(this + 0xc) = pvVar2;
      if (pvVar2 == (void *)0x0) {
        *(undefined4 *)(this + 4) = 0;
        *(undefined4 *)(this + 8) = 0;
        return 0;
      }
      *(size_t *)(this + 4) = __size;
    }
    memcpy((void *)(*(int *)(this + 0xc) + *(int *)(this + 8)),param_1,param_2);
    iVar5 = *(int *)(this + 8);
    *(int *)(this + 8) = param_2 + iVar5;
    *(undefined1 *)(*(int *)(this + 0xc) + param_2 + iVar5) = 0;
  }
  return 1;
}


