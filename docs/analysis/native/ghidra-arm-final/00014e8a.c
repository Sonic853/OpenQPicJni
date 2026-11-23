/* Ghidra pseudocode; not original source. GetSubBlocksLen */

/* GifImage::GetSubBlocksLen(unsigned int) const */

int GifImage::GetSubBlocksLen(void *arg0,int arg1)

{
  int iVar1;
  uint uVar2;
  
  for (uVar2 = arg1; (uVar2 < *(uint *)((int)arg0 + 4) && (*(byte *)(*(int *)arg0 + uVar2) != 0));
      uVar2 = uVar2 + *(byte *)(*(int *)arg0 + uVar2) + 1) {
  }
  iVar1 = 0;
  if ((uint)arg1 < uVar2) {
    iVar1 = (uVar2 - arg1) + 1;
  }
  return iVar1;
}


