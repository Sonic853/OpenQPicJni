/* Ghidra pseudocode; not original source. BuildColorTable */

/* GifImage::BuildColorTable(unsigned char const*, int) */

void * GifImage::BuildColorTable(void *arg0,void *arg1,int arg2)

{
  void *pvVar1;
  uint uVar2;
  int iVar3;
  
  if (((void *)(*(int *)arg0 + *(int *)((int)arg0 + 4)) < (void *)((int)arg1 + arg2 * 3)) ||
     (pvVar1 = malloc(arg2 << 2), pvVar1 == (void *)0x0)) {
    pvVar1 = (void *)0x0;
  }
  else {
    for (iVar3 = 0; iVar3 < arg2; iVar3 = iVar3 + 1) {
      if (*(char *)((int)arg0 + 0x1c) == '\0') {
        uVar2 = (uint)*(byte *)((int)arg1 + 1) << 8 |
                *(byte *)((int)arg1 + 2) | 0xff000000 | (uint)*(byte *)arg1 << 0x10;
      }
      else {
        uVar2 = (uint)*(byte *)((int)arg1 + 1) << 8 |
                *(byte *)arg1 | 0xff000000 | (uint)*(byte *)((int)arg1 + 2) << 0x10;
      }
      *(uint *)((int)pvVar1 + iVar3 * 4) = uVar2;
      arg1 = (void *)((int)arg1 + 3);
    }
  }
  return pvVar1;
}


