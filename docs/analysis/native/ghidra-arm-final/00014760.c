/* Ghidra pseudocode; not original source. FUN_00014760 */

undefined4 FUN_00014760(int param_1,int param_2,byte *param_3,int param_4,int param_5,int param_6)

{
  ushort uVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  ushort *puVar5;
  int iVar6;
  uint uVar7;
  byte *pbVar8;
  ushort *puVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  undefined4 *puVar15;
  int iVar16;
  uint local_54;
  uint local_48;
  uint local_44;
  byte *local_40;
  int local_3c;
  int local_38;
  
  iVar4 = *(int *)(param_1 + 0x35);
  uVar13 = param_6 - 1;
  puVar9 = (ushort *)(iVar4 + param_2 * 0x28);
  local_44 = 0;
  for (; iVar10 = param_2, 1 < param_6; param_6 = param_6 >> 1) {
    local_44 = local_44 + 1;
  }
  do {
    iVar10 = iVar10 + -1;
    if (iVar10 < 0) goto LAB_0001484e;
    iVar16 = *(int *)(iVar4 + iVar10 * 0x28 + 0xc);
  } while (iVar16 == 3);
  if (iVar16 == 2) {
LAB_0001484e:
    iVar16 = *(int *)(param_1 + 0xc);
    iVar10 = *(int *)(param_1 + 0xc);
    iVar6 = *(int *)(param_1 + 0x10);
    iVar3 = *(int *)(param_1 + 0x10);
    if (param_2 < 1) {
      uVar14 = 0;
      local_54 = 0;
    }
    else {
      puVar5 = (ushort *)(iVar4 + param_2 * 0x28 + -0x28);
      local_54 = (uint)*puVar5;
      iVar16 = local_54 + puVar5[2];
      if (iVar10 < (int)(local_54 + puVar5[2])) {
        iVar16 = iVar10;
      }
      uVar14 = (uint)puVar5[1];
      iVar6 = uVar14 + puVar5[3];
      if (iVar3 < (int)(uVar14 + puVar5[3])) {
        iVar6 = iVar3;
      }
    }
    for (; (int)uVar14 < iVar6; uVar14 = uVar14 + 1) {
      if ((uVar13 & uVar14) == uVar13) {
        puVar15 = (undefined4 *)
                  (param_4 +
                  param_5 * ((int)uVar14 >> (local_44 & 0xff)) +
                  ((int)local_54 >> (local_44 & 0xff)) * 4);
        for (uVar11 = local_54; (int)uVar11 < iVar16; uVar11 = uVar11 + 1) {
          if ((uVar13 & uVar11) == uVar13) {
            *puVar15 = *(undefined4 *)(param_1 + 0x18);
            puVar15 = puVar15 + 1;
          }
        }
      }
    }
  }
  uVar1 = *puVar9;
  local_38 = (uint)uVar1 + (uint)puVar9[2];
  iVar4 = *(int *)(param_1 + 0xc);
  if (iVar4 < local_38) {
    local_38 = iVar4;
  }
  uVar14 = (uint)puVar9[1];
  iVar10 = *(int *)(param_1 + 0x10);
  local_54 = uVar14 + puVar9[3];
  if (iVar10 < (int)local_54) {
    local_54 = iVar10;
  }
  iVar10 = iVar10 * iVar4;
  iVar4 = (uint)puVar9[3] * (uint)puVar9[2];
  if (iVar4 - iVar10 != 0 && iVar10 <= iVar4) {
    iVar4 = iVar10;
  }
  uVar11 = 0;
  uVar12 = 8;
  local_3c = 0;
  local_48 = uVar14;
  local_40 = param_3;
  while (((int)local_48 < (int)local_54 && (local_40 < param_3 + iVar4))) {
    uVar7 = local_48;
    if (((*(int *)(puVar9 + 10) == 0) ||
        (uVar7 = uVar14 + uVar11, (int)(uVar14 + uVar11) < (int)local_54)) &&
       ((uVar13 & uVar7) == uVar13)) {
      puVar15 = (undefined4 *)
                (param_4 + ((int)(uint)uVar1 >> (local_44 & 0xff)) * 4 +
                param_5 * ((int)uVar7 >> (local_44 & 0xff)));
      iVar10 = *(int *)(puVar9 + 0xe);
      if (iVar10 == 0) {
        iVar10 = *(int *)(param_1 + 0x21);
      }
      uVar7 = *(uint *)(puVar9 + 8);
      uVar2 = *puVar9;
      for (pbVar8 = local_40; (int)(pbVar8 + ((uint)uVar2 - (int)local_40)) < local_38;
          pbVar8 = pbVar8 + 1) {
        if (((uint)(pbVar8 + ((uint)uVar2 - (int)local_40)) & uVar13) == uVar13) {
          if (*pbVar8 != uVar7) {
            *puVar15 = *(undefined4 *)((uint)*pbVar8 * 4 + iVar10);
          }
          puVar15 = puVar15 + 1;
        }
      }
    }
    local_40 = local_40 + puVar9[2];
    if (*(int *)(puVar9 + 10) != 0) {
      uVar11 = uVar11 + uVar12;
      while ((int)(uint)puVar9[3] <= (int)uVar11) {
        if (local_3c != 0) {
          uVar12 = uVar12 / 2;
        }
        local_3c = local_3c + 1;
        uVar11 = uVar12 / 2;
      }
    }
    local_48 = local_48 + 1;
  }
  return 1;
}


