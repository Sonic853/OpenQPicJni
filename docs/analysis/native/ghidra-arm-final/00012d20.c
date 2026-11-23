/* Ghidra pseudocode; not original source. FindTag */

/* ExifParser::FindTag(int, int) const */

void * ExifParser::FindTag(void *arg0,int arg1,int arg2)

{
  ushort *puVar1;
  int iVar2;
  int iVar3;
  
  if ((uint)arg2 < 4) {
    iVar3 = *(int *)((arg2 + 0xc) * 4 + (int)arg0);
    if (iVar3 == 0) {
      return (void *)0x0;
    }
    for (iVar2 = 0; iVar2 < *(int *)(iVar3 + 8); iVar2 = iVar2 + 1) {
      puVar1 = (ushort *)(*(int *)(iVar3 + 0xc) + iVar2 * 0x10);
      if ((uint)*puVar1 == arg1) {
        return puVar1;
      }
    }
  }
  return (void *)0x0;
}


