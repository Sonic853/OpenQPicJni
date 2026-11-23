/* Ghidra pseudocode; not original source. DecodeFrame */

/* GifImage::DecodeFrame(int, unsigned char*) */

uchar GifImage::DecodeFrame(void *arg0,int arg1,void *arg2)

{
  void *pvVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int arg2_00;
  
  if (((-1 < arg1) && (arg1 < *(int *)((int)arg0 + 0x31))) && (arg2 != (void *)0x0)) {
    if (*(int *)((int)arg0 + 0x25) == 0) {
      pvVar1 = operator_new(DAT_00014df4);
      memset(pvVar1,0,DAT_00014df4);
      *(char *)((int)arg0 + 0x25) = (char)pvVar1;
      *(char *)((int)arg0 + 0x26) = (char)((uint)pvVar1 >> 8);
      *(char *)((int)arg0 + 0x27) = (char)((uint)pvVar1 >> 0x10);
      *(char *)((int)arg0 + 0x28) = (char)((uint)pvVar1 >> 0x18);
    }
    pvVar1 = *(void **)((int)arg0 + 0x25);
    if (pvVar1 != (void *)0x0) {
      iVar4 = *(int *)((int)arg0 + 0x35) + arg1 * 0x28;
      arg2_00 = (uint)*(ushort *)(iVar4 + 4) * (uint)*(ushort *)(iVar4 + 6);
      iVar2 = *(int *)((int)arg0 + 0xc) * *(int *)((int)arg0 + 0x10);
      if (arg2_00 - iVar2 != 0 && iVar2 <= arg2_00) {
        arg2_00 = iVar2;
      }
      iVar3 = 0;
      iVar2 = ff_lzw_decode_init(pvVar1,*(void **)(iVar4 + 0x20),*(int *)(iVar4 + 0x24),0);
      if (((iVar2 != 0) || (iVar3 = ff_lzw_decode(pvVar1,arg2,arg2_00), -1 < iVar3)) &&
         ((iVar3 < arg2_00 && (*(int *)(iVar4 + 0x10) != -1)))) {
        memset((void *)((int)arg2 + iVar3),*(int *)(iVar4 + 0x10),arg2_00 - iVar3);
      }
      return (byte)((uint)((iVar3 >> 0x1f) - iVar3) >> 0x1f);
    }
  }
  return '\0';
}


