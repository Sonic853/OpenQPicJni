/* Ghidra pseudocode; not original source. GetNextBlockLen */

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00014fa0) */
/* WARNING: Removing unreachable block (ram,0x00014fa0) */
/* GifImage::GetNextBlockLen() const */

int GifImage::GetNextBlockLen(void *arg0)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  iVar2 = GetNextBlock(arg0);
  uVar1 = *(uint *)((int)arg0 + 8);
  iVar4 = 0;
  if (*(uint *)((int)arg0 + 4) <= uVar1) {
    return 0;
  }
  switch(iVar2) {
  case 0:
    return -1;
  case 1:
    iVar2 = GetSubBlocksLen(arg0,uVar1 + 0xe);
    if (0 < iVar2) {
      return iVar2 + 0xe;
    }
    break;
  case 2:
    iVar2 = GetSubBlocksLen(arg0,uVar1 + 2);
    if (0 < iVar2) {
      return iVar2 + 2;
    }
    break;
  case 3:
    return 8;
  case 4:
    iVar2 = GetSubBlocksLen(arg0,uVar1 + 0xf);
    if (0 < iVar2) {
      return iVar2 + 0xf;
    }
    break;
  case 5:
    uVar3 = (uint)*(byte *)(uVar1 + *(int *)arg0 + 9);
    iVar4 = ((int)uVar3 >> 7) * 3 << (uVar3 & 7) + 1;
    iVar2 = GetSubBlocksLen(arg0,uVar1 + 0xb + iVar4);
    if (0 < iVar2) {
      return iVar4 + 0xb + iVar2;
    }
    break;
  case 6:
    iVar4 = 1;
  default:
    goto switchD_00014fa0_default;
  }
  iVar4 = 0;
switchD_00014fa0_default:
  return iVar4;
}


