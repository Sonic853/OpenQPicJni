/* Ghidra pseudocode; not original source. GetNextBlock */

/* GifImage::GetNextBlock() const */

int GifImage::GetNextBlock(void *arg0)

{
  char cVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  
  uVar3 = *(uint *)((int)arg0 + 8);
  iVar4 = 0;
  if (uVar3 < *(uint *)((int)arg0 + 4)) {
    cVar1 = *(char *)(*(int *)arg0 + uVar3);
    if (cVar1 == ',') {
      iVar4 = 5;
    }
    else if (cVar1 == ';') {
      iVar4 = 6;
    }
    else if ((cVar1 == '!') && (uVar3 + 1 < *(uint *)((int)arg0 + 4))) {
      bVar2 = *(byte *)(*(int *)arg0 + uVar3 + 1);
      if (bVar2 == 0xf9) {
        iVar4 = 3;
      }
      else {
        if (bVar2 < 0xfa) {
          if (bVar2 == 1) {
            return 4;
          }
        }
        else {
          if (bVar2 == 0xfe) {
            return 2;
          }
          if (bVar2 == 0xff) {
            return 1;
          }
        }
        iVar4 = 0;
      }
    }
  }
  return iVar4;
}


