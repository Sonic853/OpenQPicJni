/* Ghidra pseudocode; not original source. ff_lzw_decode_init */

/* ff_lzw_decode_init(LZWState*, unsigned char const*, int, int) */

int ff_lzw_decode_init(void *arg0,void *arg1,int arg2,int arg3)

{
  ushort uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  *(void **)arg0 = arg1;
  *(void **)((int)arg0 + 4) = (void *)((int)arg1 + arg2);
  if (arg1 < (void *)((int)arg1 + arg2)) {
    *(int *)arg0 = (int)arg1 + 1;
    iVar2 = DAT_00014af0;
    iVar5 = DAT_00014aec;
    uVar3 = (uint)*(byte *)arg1;
    if (uVar3 - 1 < 0xb) {
      *(undefined4 *)((int)arg0 + 0xc) = 0;
      *(undefined4 *)((int)arg0 + 8) = 0;
      *(undefined4 *)((int)arg0 + iVar5) = 0;
      uVar4 = uVar3 + 1;
      uVar1 = *(ushort *)(uVar4 * 2 + iVar2 + 0x14ab6);
      *(uint *)((int)arg0 + 0x1c) = uVar3;
      *(int *)((int)arg0 + 0x10) = arg3;
      *(uint *)((int)arg0 + 0x18) = (uint)uVar1;
      iVar5 = 1 << uVar3;
      *(int *)((int)arg0 + 0x28) = iVar5 + 2;
      *(int *)((int)arg0 + 0x34) = iVar5 + 2;
      *(uint *)((int)arg0 + 0x14) = uVar4;
      *(int *)((int)arg0 + 0x40) = (int)arg0 + 0x44;
      *(int *)((int)arg0 + 0x2c) = 1 << (uVar4 & 0xff);
      *(int *)((int)arg0 + 0x20) = iVar5;
      *(int *)((int)arg0 + 0x24) = iVar5 + 1;
      *(undefined4 *)((int)arg0 + 0x38) = 0xffffffff;
      *(undefined4 *)((int)arg0 + 0x3c) = 0xffffffff;
      *(uint *)((int)arg0 + 0x30) = (uint)(arg3 == 1);
      return 0;
    }
  }
  return -1;
}


