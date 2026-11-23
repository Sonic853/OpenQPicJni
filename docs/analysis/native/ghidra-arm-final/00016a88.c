/* Ghidra pseudocode; not original source. FUN_00016a88 */

undefined4 FUN_00016a88(uint param_1,int param_2,undefined4 param_3,int param_4)

{
  bool bVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  uint *puVar8;
  uint *puVar9;
  int iVar10;
  bool bVar11;
  uint local_44;
  uint local_40;
  int local_28;
  uint local_24;
  uint *local_20;
  undefined1 local_1c;
  undefined1 local_1b;
  
  uVar3 = param_1 & 3;
  local_20 = *(uint **)(param_2 + 0x4c) + 1;
  uVar6 = **(uint **)(param_2 + 0x4c);
  puVar9 = local_20;
  if (param_4 == 0) {
    local_1b = 0;
    local_1c = 3;
    local_24 = uVar6 << 8;
  }
  else {
    local_24 = uVar6;
    if (param_4 < 3) {
      local_24 = uVar6 << 0x10;
      local_1b = (undefined1)(uVar6 >> 0x10);
      local_1c = 2;
      puVar9 = local_20 + (uVar6 >> 0x10 & 0xff);
    }
  }
  if (uVar3 == 2) {
    puVar9 = *(uint **)(param_2 + 0x38);
  }
  if ((*(uint *)(param_2 + 0x50) & 1) == 0) {
    bVar2 = false;
LAB_00016ae4:
    do {
      while( true ) {
        local_44 = *puVar9;
        if (local_44 == 0) goto LAB_00016cbc;
        if (param_4 == 2) {
          local_40 = puVar9[1];
          puVar8 = puVar9 + 2;
        }
        else {
          local_44 = (uint)(ushort)*puVar9;
          local_40 = (uint)*(ushort *)((int)puVar9 + 2);
          puVar8 = puVar9 + 1;
        }
        uVar7 = (local_40 & 0xfffffffe) + *(int *)(param_2 + 0x48);
        uVar6 = FUN_000169b6(param_3,0xf);
        bVar1 = uVar7 <= uVar6;
        bVar11 = uVar7 + (local_44 & 0xfffffffe) <= uVar6;
        uVar6 = (local_40 & 1) << 1 | local_44 & 1;
        if (uVar6 != 1) break;
        if (uVar3 == 0) {
          if (bVar1 && !bVar11) {
            uVar6 = *puVar8;
            if (puVar8[1] == 0xfffffffe) {
              return 9;
            }
            local_28 = param_2 + 0x58;
            if (puVar8[1] == 0xffffffff) {
              iVar4 = 1;
LAB_00016bae:
              uVar5 = FUN_000169b6(param_3,0xd);
              *(undefined4 *)(param_2 + 0x20) = uVar5;
              if (iVar4 == 2) {
                *(int *)(param_2 + 0x2c) = local_28;
                local_28 = param_2 + 0x2c;
              }
              *(int *)(param_2 + 0x24) = local_28;
LAB_00016c56:
              *(uint **)(param_2 + 0x28) = puVar8;
              return 6;
            }
            uVar5 = FUN_0001679a(puVar8 + 1);
            iVar4 = __cxa_type_match(param_2,uVar5,-((int)uVar6 >> 0x1f),&local_28);
            if (iVar4 != 0) goto LAB_00016bae;
          }
        }
        else {
          iVar10 = *(int *)(param_2 + 0x20);
          iVar4 = FUN_000169b6(param_3,0xd);
          if ((iVar10 == iVar4) && (puVar8 == *(uint **)(param_2 + 0x28))) {
            uVar5 = FUN_000165f4(puVar8);
            FUN_00016a00(param_3,0xf,uVar5);
LAB_00016bf0:
            uVar5 = 0;
            iVar4 = param_2;
            goto LAB_00016bf2;
          }
        }
        puVar9 = puVar8 + 2;
      }
      if (uVar6 != 0) {
        if (uVar6 != 2) {
          return 9;
        }
        uVar6 = *puVar8 & 0x7fffffff;
        if (uVar3 == 0) {
          if ((bVar1 && !bVar11) && ((-1 < (int)(param_1 << 0x1c) || (uVar6 == 0)))) {
            uVar7 = 0;
            do {
              if (uVar7 == uVar6) {
                uVar5 = FUN_000169b6(param_3,0xd);
                *(int *)(param_2 + 0x24) = local_28;
                *(undefined4 *)(param_2 + 0x20) = uVar5;
                goto LAB_00016c56;
              }
              uVar7 = uVar7 + 1;
              local_28 = param_2 + 0x58;
              uVar5 = FUN_0001679a(puVar8 + uVar7);
              iVar4 = __cxa_type_match(param_2,uVar5,0,&local_28);
            } while (iVar4 == 0);
          }
        }
        else {
          iVar10 = *(int *)(param_2 + 0x20);
          iVar4 = FUN_000169b6(param_3,0xd);
          if ((iVar10 == iVar4) && (puVar8 == *(uint **)(param_2 + 0x28))) {
            *(uint *)(param_2 + 0x28) = uVar6;
            *(undefined4 *)(param_2 + 0x30) = 4;
            *(undefined4 *)(param_2 + 0x2c) = 0;
            *(uint **)(param_2 + 0x34) = puVar8 + 1;
            if ((int)*puVar8 < 0) {
              uVar5 = FUN_000165f4(puVar8 + uVar6 + 1);
              FUN_00016a00(param_3,0xf,uVar5);
              goto LAB_00016bf0;
            }
            bVar2 = true;
          }
        }
        if ((int)*puVar8 < 0) {
          puVar8 = puVar8 + 1;
        }
        puVar9 = puVar8 + uVar6 + 1;
        goto LAB_00016ae4;
      }
      puVar9 = puVar8 + 1;
    } while ((uVar3 == 0) || (!bVar1 || bVar11));
    iVar4 = FUN_000165f4(puVar8);
    *(uint **)(param_2 + 0x38) = puVar9;
    iVar10 = __cxa_begin_cleanup(param_2);
    if (iVar10 == 0) {
      return 9;
    }
    uVar5 = 0xf;
  }
  else {
    bVar2 = false;
LAB_00016cbc:
    if (param_4 < 3) {
      iVar4 = __gnu_unwind_execute(param_3,&local_24);
    }
    else {
      iVar4 = FUN_000167aa();
    }
    if (iVar4 != 0) {
      return 9;
    }
    if (!bVar2) {
      return 8;
    }
    uVar5 = FUN_000169b6(param_3,0xf);
    FUN_00016a00(param_3,0xe,uVar5);
    uVar5 = 0xf;
    iVar4 = *(int *)(DAT_00016d04 + 0x16cf8);
  }
LAB_00016bf2:
  FUN_00016a00(param_3,uVar5,iVar4);
  return 7;
}


