/* Ghidra pseudocode; not original source. ff_lzw_decode */

/* ff_lzw_decode(LZWState*, unsigned char*, int) */

int ff_lzw_decode(void *arg0,void *arg1,int arg2)

{
  ushort uVar1;
  uint uVar2;
  undefined1 *puVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  byte *pbVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  byte *pbVar12;
  uint uVar13;
  int local_30;
  undefined1 *local_2c;
  
  if (*(int *)((int)arg0 + 0x24) < 0) {
    local_30 = 0;
  }
  else {
    puVar3 = *(undefined1 **)((int)arg0 + 0x40);
    iVar9 = DAT_00014c84 + 0x14b1a;
    iVar11 = DAT_00014c88 + 0x14b1c;
    uVar4 = *(uint *)((int)arg0 + 0x38);
    uVar13 = *(uint *)((int)arg0 + 0x3c);
    local_30 = arg2;
    local_2c = arg1;
LAB_00014b22:
    do {
      if (puVar3 <= (undefined1 *)((int)arg0 + 0x44)) {
        uVar5 = *(uint *)((int)arg0 + 0x14);
        while (iVar6 = DAT_00014c8c, uVar2 = *(uint *)((int)arg0 + 8), (int)uVar2 < (int)uVar5) {
          pbVar12 = *(byte **)((int)arg0 + 4);
          if (*(int *)((int)arg0 + DAT_00014c8c) == 0) {
            pbVar7 = *(byte **)arg0;
            if (pbVar12 <= pbVar7) goto LAB_00014c66;
            *(byte **)arg0 = pbVar7 + 1;
            *(uint *)((int)arg0 + iVar6) = (uint)*pbVar7;
          }
          pbVar7 = *(byte **)arg0;
          if (pbVar12 <= pbVar7) goto LAB_00014c66;
          *(byte **)arg0 = pbVar7 + 1;
          *(uint *)((int)arg0 + 0xc) = (uint)*pbVar7 << (uVar2 & 0xff) | *(uint *)((int)arg0 + 0xc);
          *(uint *)((int)arg0 + 8) = uVar2 + 8;
          *(int *)((int)arg0 + iVar6) = *(int *)((int)arg0 + iVar6) + -1;
        }
        uVar8 = *(uint *)((int)arg0 + 0xc);
        *(uint *)((int)arg0 + 8) = uVar2 - uVar5;
        *(uint *)((int)arg0 + 0xc) = uVar8 >> (uVar5 & 0xff);
        uVar8 = *(uint *)((int)arg0 + 0x18) & uVar8;
        if (uVar8 != *(uint *)((int)arg0 + 0x24)) {
          if (uVar8 == *(uint *)((int)arg0 + 0x20)) {
            uVar4 = *(int *)((int)arg0 + 0x1c) + 1;
            uVar1 = *(ushort *)(uVar4 * 2 + iVar11);
            *(uint *)((int)arg0 + 0x14) = uVar4;
            *(undefined4 *)((int)arg0 + 0x34) = *(undefined4 *)((int)arg0 + 0x28);
            *(uint *)((int)arg0 + 0x18) = (uint)uVar1;
            *(int *)((int)arg0 + 0x2c) = 1 << (uVar4 & 0xff);
            uVar4 = 0xffffffff;
            uVar13 = 0xffffffff;
            goto LAB_00014b22;
          }
          if (uVar8 == *(uint *)((int)arg0 + 0x34)) {
            if (-1 < (int)uVar4) {
              *puVar3 = (char)uVar4;
              puVar3 = puVar3 + 1;
              uVar5 = uVar13;
LAB_00014be8:
              for (; *(int *)((int)arg0 + 0x28) <= (int)uVar5;
                  uVar5 = (uint)*(ushort *)((int)arg0 + (uVar5 + 0x1020) * 2 + 4)) {
                *puVar3 = *(undefined1 *)((int)arg0 + uVar5 + 0x1044);
                puVar3 = puVar3 + 1;
              }
              *puVar3 = (char)uVar5;
              puVar3 = puVar3 + 1;
              iVar10 = *(int *)((int)arg0 + 0x2c);
              iVar6 = *(int *)((int)arg0 + 0x34);
              if ((iVar6 < iVar10) && (-1 < (int)uVar13)) {
                *(char *)((int)arg0 + iVar6 + 0x1044) = (char)uVar5;
                *(int *)((int)arg0 + 0x34) = iVar6 + 1;
                *(short *)((int)arg0 + (iVar6 + 0x1020) * 2 + 4) = (short)uVar13;
              }
              uVar4 = uVar5;
              uVar13 = uVar8;
              if ((iVar10 - *(int *)((int)arg0 + 0x30) <= *(int *)((int)arg0 + 0x34)) &&
                 (*(int *)((int)arg0 + 0x14) < 0xc)) {
                iVar6 = *(int *)((int)arg0 + 0x14) + 1;
                *(int *)((int)arg0 + 0x14) = iVar6;
                uVar1 = *(ushort *)(iVar6 * 2 + iVar9);
                *(int *)((int)arg0 + 0x2c) = iVar10 << 1;
                *(uint *)((int)arg0 + 0x18) = (uint)uVar1;
              }
              goto LAB_00014b22;
            }
          }
          else {
            uVar5 = uVar8;
            if ((int)uVar8 < (int)*(uint *)((int)arg0 + 0x34)) goto LAB_00014be8;
          }
        }
LAB_00014c66:
        *(undefined4 *)((int)arg0 + 0x24) = 0xffffffff;
        break;
      }
      puVar3 = puVar3 + -1;
      local_30 = local_30 + -1;
      *local_2c = *puVar3;
      local_2c = local_2c + 1;
    } while (local_30 != 0);
    *(undefined1 **)((int)arg0 + 0x40) = puVar3;
    *(uint *)((int)arg0 + 0x38) = uVar4;
    *(uint *)((int)arg0 + 0x3c) = uVar13;
    local_30 = arg2 - local_30;
  }
  return local_30;
}


