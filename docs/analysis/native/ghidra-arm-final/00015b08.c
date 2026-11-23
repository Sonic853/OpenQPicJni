/* Ghidra pseudocode; not original source. GrowBuffer */

/* ArrayT<char>::GrowBuffer(int) */

undefined4 __thiscall ArrayT<char>::GrowBuffer(ArrayT<char> *this,int param_1)

{
  undefined4 uVar1;
  void *pvVar2;
  int iVar3;
  int iVar4;
  size_t __size;
  
  iVar3 = *(int *)(this + 4);
  uVar1 = 1;
  if (iVar3 < param_1) {
    iVar4 = *(int *)this;
    if (*(int *)this < 1) {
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
    __size = iVar3 + iVar4;
    if (iVar3 + iVar4 < param_1) {
      __size = param_1;
    }
    pvVar2 = realloc(*(void **)(this + 0xc),__size);
    *(void **)(this + 0xc) = pvVar2;
    if (pvVar2 == (void *)0x0) {
      *(undefined4 *)(this + 4) = 0;
      *(undefined4 *)(this + 8) = 0;
      uVar1 = 0;
    }
    else {
      *(size_t *)(this + 4) = __size;
      uVar1 = 1;
    }
  }
  return uVar1;
}


