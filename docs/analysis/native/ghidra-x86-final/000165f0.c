/* Ghidra pseudocode; not original source. ff_lzw_decode */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */
/* ff_lzw_decode(LZWState*, unsigned char*, int) */

int ff_lzw_decode(void *arg0,void *arg1,int arg2)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  byte *pbVar4;
  byte *pbVar5;
  uint uVar6;
  undefined1 *puVar7;
  int iVar8;
  byte bVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  byte local_28;
  undefined1 *local_24;
  int local_18;
  uint local_14;
  
  if (*(int *)((int)arg0 + 0x24) < 0) {
    return 0;
  }
  local_18 = arg2;
  uVar12 = *(uint *)((int)arg0 + 0x38);
  local_24 = *(undefined1 **)((int)arg0 + 0x40);
  local_14 = *(uint *)((int)arg0 + 0x3c);
  do {
    while (local_24 <= (undefined1 *)((int)arg0 + 0x44U)) {
      iVar8 = *(int *)((int)arg0 + 0x14);
      iVar10 = *(int *)((int)arg0 + 8);
      if (iVar10 < iVar8) {
        iVar11 = *(int *)((int)arg0 + 0x4044);
        pbVar4 = *(byte **)arg0;
        do {
          pbVar5 = pbVar4;
          if (iVar11 == 0) {
            if (*(byte **)((int)arg0 + 4) <= pbVar4) goto LAB_000166e6;
            pbVar5 = pbVar4 + 1;
            *(byte **)arg0 = pbVar5;
            *(uint *)((int)arg0 + 0x4044) = (uint)*pbVar4;
          }
          if (*(byte **)((int)arg0 + 4) <= pbVar5) goto LAB_000166e6;
          pbVar4 = pbVar5 + 1;
          *(byte **)arg0 = pbVar4;
          bVar1 = *pbVar5;
          iVar11 = *(int *)((int)arg0 + 0x4044) + -1;
          *(int *)((int)arg0 + 0x4044) = iVar11;
          bVar9 = (byte)iVar10;
          iVar10 = iVar10 + 8;
          *(int *)((int)arg0 + 8) = iVar10;
          uVar3 = (uint)bVar1 << (bVar9 & 0x1f) | *(uint *)((int)arg0 + 0xc);
          *(uint *)((int)arg0 + 0xc) = uVar3;
        } while (iVar10 < iVar8);
      }
      else {
        uVar3 = *(uint *)((int)arg0 + 0xc);
      }
      uVar6 = uVar3 & *(uint *)((int)arg0 + 0x18);
      local_28 = (byte)iVar8;
      *(int *)((int)arg0 + 8) = iVar10 - iVar8;
      *(uint *)((int)arg0 + 0xc) = uVar3 >> (local_28 & 0x1f);
      if (*(uint *)((int)arg0 + 0x24) == uVar6) goto LAB_000166e6;
      if (*(uint *)((int)arg0 + 0x20) == uVar6) {
        uVar12 = 0xffffffff;
        local_14 = 0xffffffff;
        iVar8 = *(int *)((int)arg0 + 0x1c) + 1;
        uVar2 = *(ushort *)(&DAT_00018f80 + iVar8 * 2);
        *(int *)((int)arg0 + 0x14) = iVar8;
        *(uint *)((int)arg0 + 0x18) = (uint)uVar2;
        *(undefined4 *)((int)arg0 + 0x34) = *(undefined4 *)((int)arg0 + 0x28);
        *(int *)((int)arg0 + 0x2c) = 1 << ((byte)iVar8 & 0x1f);
      }
      else {
        if (*(uint *)((int)arg0 + 0x34) == uVar6) {
          if ((int)uVar12 < 0) goto LAB_000166e6;
          *local_24 = (char)uVar12;
          local_24 = local_24 + 1;
          uVar3 = local_14;
        }
        else {
          uVar3 = uVar6;
          if ((int)*(uint *)((int)arg0 + 0x34) <= (int)uVar6) {
LAB_000166e6:
            *(undefined4 *)((int)arg0 + 0x24) = 0xffffffff;
            goto LAB_000166f1;
          }
        }
        puVar7 = local_24;
        if (*(int *)((int)arg0 + 0x28) <= (int)uVar3) {
          do {
            local_24 = puVar7 + 1;
            *puVar7 = *(undefined1 *)((int)arg0 + uVar3 + 0x1044);
            uVar3 = (uint)*(ushort *)((int)arg0 + uVar3 * 2 + 0x2044);
            puVar7 = local_24;
          } while (*(int *)((int)arg0 + 0x28) <= (int)uVar3);
        }
        puVar7 = local_24 + 1;
        *local_24 = (char)uVar3;
        iVar10 = *(int *)((int)arg0 + 0x2c);
        iVar11 = *(int *)((int)arg0 + 0x34);
        iVar8 = iVar11;
        if ((iVar11 < iVar10) && (-1 < (int)local_14)) {
          *(char *)((int)arg0 + iVar11 + 0x1044) = (char)uVar3;
          iVar8 = iVar11 + 1;
          *(int *)((int)arg0 + 0x34) = iVar8;
          *(undefined2 *)((int)arg0 + iVar11 * 2 + 0x2044) = (undefined2)local_14;
        }
        uVar12 = uVar3;
        local_24 = puVar7;
        local_14 = uVar6;
        if ((iVar10 - *(int *)((int)arg0 + 0x30) <= iVar8) && (*(int *)((int)arg0 + 0x14) < 0xc)) {
          iVar8 = *(int *)((int)arg0 + 0x14) + 1;
          *(int *)((int)arg0 + 0x14) = iVar8;
          uVar2 = *(ushort *)(&DAT_00018f80 + iVar8 * 2);
          *(int *)((int)arg0 + 0x2c) = iVar10 * 2;
          *(uint *)((int)arg0 + 0x18) = (uint)uVar2;
        }
      }
    }
    puVar7 = local_24 + -1;
    local_24 = local_24 + -1;
    local_18 = local_18 + -1;
    *(undefined1 *)arg1 = *puVar7;
    arg1 = (void *)((int)arg1 + 1);
  } while (local_18 != 0);
LAB_000166f1:
  *(undefined1 **)((int)arg0 + 0x40) = local_24;
  *(uint *)((int)arg0 + 0x38) = uVar12;
  *(uint *)((int)arg0 + 0x3c) = local_14;
  return arg2 - local_18;
}


