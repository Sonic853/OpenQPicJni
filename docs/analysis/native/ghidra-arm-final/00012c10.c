/* Ghidra pseudocode; not original source. CalcValueSize */

/* ExifDirectory::CalcValueSize() const */

int ExifDirectory::CalcValueSize(void *arg0)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0;
  for (iVar3 = 0; iVar3 < *(int *)((int)arg0 + 8); iVar3 = iVar3 + 1) {
    uVar1 = *(uint *)(*(int *)((int)arg0 + 0xc) + iVar3 * 0x10 + 8);
    if (4 < uVar1) {
      iVar2 = iVar2 + uVar1;
    }
  }
  return iVar2;
}


