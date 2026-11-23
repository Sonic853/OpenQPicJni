/* Ghidra pseudocode; not original source. ff_lzw_decode_init */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */
/* ff_lzw_decode_init(LZWState*, unsigned char const*, int, int) */

int ff_lzw_decode_init(void *arg0,void *arg1,int arg2,int arg3)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  
  *(void **)arg0 = arg1;
  *(void **)((int)arg0 + 4) = (void *)(arg2 + (int)arg1);
  if (arg1 < (void *)(arg2 + (int)arg1)) {
    *(int *)arg0 = (int)arg1 + 1;
    bVar1 = *(byte *)arg1;
    if ((byte)(bVar1 - 1) < 0xb) {
      *(uint *)((int)arg0 + 0x1c) = (uint)bVar1;
      iVar3 = bVar1 + 1;
      uVar2 = *(ushort *)(&DAT_00018f80 + iVar3 * 2);
      *(int *)((int)arg0 + 0x14) = iVar3;
      *(undefined4 *)((int)arg0 + 0xc) = 0;
      *(uint *)((int)arg0 + 0x18) = (uint)uVar2;
      *(undefined4 *)((int)arg0 + 8) = 0;
      *(int *)((int)arg0 + 0x2c) = 1 << ((byte)iVar3 & 0x1f);
      iVar3 = 1 << (bVar1 & 0x1f);
      *(int *)((int)arg0 + 0x24) = iVar3 + 1;
      *(int *)((int)arg0 + 0x40) = (int)arg0 + 0x44;
      *(undefined4 *)((int)arg0 + 0x4044) = 0;
      *(int *)((int)arg0 + 0x20) = iVar3;
      *(int *)((int)arg0 + 0x28) = iVar3 + 2;
      *(undefined4 *)((int)arg0 + 0x38) = 0xffffffff;
      *(undefined4 *)((int)arg0 + 0x3c) = 0xffffffff;
      *(int *)((int)arg0 + 0x10) = arg3;
      *(int *)((int)arg0 + 0x34) = iVar3 + 2;
      *(uint *)((int)arg0 + 0x30) = (uint)(arg3 == 1);
      return 0;
    }
  }
  return -1;
}


