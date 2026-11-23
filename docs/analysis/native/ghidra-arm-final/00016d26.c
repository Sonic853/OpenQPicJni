/* Ghidra pseudocode; not original source. _Unwind_VRS_Pop */

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00016d38) */
/* WARNING: Removing unreachable block (ram,0x00016d38) */

undefined4 _Unwind_VRS_Pop(uint *param_1,undefined4 param_2,uint param_3,uint param_4)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  uint uVar3;
  uint *puVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uVar7;
  int iVar8;
  bool bVar9;
  int local_130;
  int local_124;
  undefined4 auStack_120 [32];
  undefined4 local_a0 [35];
  
  switch(param_2) {
  case 0:
    if (param_4 != 0) {
      return 2;
    }
    puVar4 = (uint *)param_1[0xe];
    uVar5 = 0;
    do {
      if ((param_3 & 0xffff & 1 << (uVar5 & 0xff)) != 0) {
        uVar6 = *puVar4;
        puVar4 = puVar4 + 1;
        param_1[uVar5 + 1] = uVar6;
      }
      uVar5 = uVar5 + 1;
    } while (uVar5 != 0x10);
    if (-1 < (int)(param_3 << 0x12)) {
      param_1[0xe] = (uint)puVar4;
      return 0;
    }
    return 0;
  case 1:
    break;
  default:
    return 2;
  case 3:
    if (param_4 != 3) {
      return 2;
    }
    uVar5 = param_3 & 0xffff;
    if (0x10 < uVar5 + (param_3 >> 0x10)) {
      return 2;
    }
    if ((*param_1 & 8) != 0) {
      *param_1 = *param_1 & 0xfffffff7;
      __gnu_Unwind_Save_WMMXD(param_1 + 0x54);
    }
    __gnu_Unwind_Save_WMMXD(local_a0);
    puVar1 = (undefined4 *)param_1[0xe];
    iVar8 = uVar5 * 2;
    puVar2 = puVar1;
    while (bVar9 = iVar8 != 0, iVar8 = iVar8 + -1, bVar9) {
      *(undefined4 *)((int)local_a0 + ((param_3 >> 0x10) * 8 - (int)puVar1) + (int)puVar2) = *puVar2
      ;
      puVar2 = puVar2 + 1;
    }
    param_1[0xe] = (uint)(puVar1 + uVar5 * 2);
    __gnu_Unwind_Restore_WMMXD(local_a0);
    return 0;
  case 4:
    if (param_4 != 0) {
      return 2;
    }
    if (param_3 < 0x11) {
      if ((*param_1 & 0x10) != 0) {
        *param_1 = *param_1 & 0xffffffef;
        __gnu_Unwind_Save_WMMXC(param_1 + 0x74);
      }
      __gnu_Unwind_Save_WMMXC(local_a0);
      puVar2 = (undefined4 *)param_1[0xe];
      uVar5 = 0;
      do {
        if ((param_3 & 1 << (uVar5 & 0xff)) != 0) {
          uVar7 = *puVar2;
          puVar2 = puVar2 + 1;
          local_a0[uVar5] = uVar7;
        }
        uVar5 = uVar5 + 1;
      } while (uVar5 != 4);
      param_1[0xe] = (uint)puVar2;
      __gnu_Unwind_Restore_WMMXC(local_a0);
      return 0;
    }
    return 2;
  }
  if ((param_4 & 0xfffffffb) != 1) {
    return 2;
  }
  uVar6 = param_3 >> 0x10;
  param_3 = param_3 & 0xffff;
  uVar5 = param_3 + uVar6;
  if (param_4 == 1) {
    if (0x10 < uVar5) {
      return 2;
    }
    if (0xf < uVar6) {
      return 2;
    }
LAB_00016e42:
    uVar5 = 0;
LAB_00016e44:
    uVar3 = *param_1;
    if ((uVar3 & 1) != 0) {
      *param_1 = uVar3 & 0xfffffffe;
      if (param_4 == 5) {
        *param_1 = uVar3 & 0xfffffffe | 2;
        __gnu_Unwind_Save_VFP_D();
      }
      else {
        *param_1 = uVar3 & 0xfffffffc;
        __gnu_Unwind_Save_VFP(param_1 + 0x12);
      }
    }
  }
  else {
    if (0x20 < uVar5) {
      return 2;
    }
    if (uVar6 < 0x10) {
      if (uVar5 < 0x11) goto LAB_00016e42;
      uVar5 = uVar5 - 0x10;
    }
    else {
      uVar5 = param_3;
      if (param_3 == 0) goto LAB_00016ec4;
    }
    if (param_4 != 5) {
      return 2;
    }
    if (uVar6 < 0x10) goto LAB_00016e44;
  }
  if ((uVar5 != 0) && ((*param_1 & 4) != 0)) {
    *param_1 = *param_1 & 0xfffffffb;
    __gnu_Unwind_Save_VFP_D_16_to_31(param_1 + 0x34);
  }
  if (param_4 == 1) {
    __gnu_Unwind_Save_VFP(local_a0);
    if (uVar5 == 0) goto LAB_00016ec4;
  }
  else {
    if (uVar6 < 0x10) {
      __gnu_Unwind_Save_VFP_D(local_a0);
    }
    if (uVar5 == 0) goto LAB_00016ec4;
    __gnu_Unwind_Save_VFP_D_16_to_31(auStack_120);
  }
  param_3 = 0x10 - uVar6;
LAB_00016ec4:
  puVar2 = (undefined4 *)param_1[0xe];
  if (0 < (int)param_3) {
    local_124 = param_3 << 1;
    puVar1 = puVar2;
    while (bVar9 = local_124 != 0, local_124 = local_124 + -1, bVar9) {
      *(undefined4 *)((int)local_a0 + (uVar6 * 8 - (int)puVar2) + (int)puVar1) = *puVar1;
      puVar1 = puVar1 + 1;
    }
    puVar2 = puVar2 + param_3 * 2;
  }
  if (uVar5 != 0) {
    uVar3 = uVar6;
    if (uVar6 < 0x10) {
      uVar3 = 0x10;
    }
    local_130 = 0;
    do {
      auStack_120[(uVar3 - 0x10) * 2 + local_130] = puVar2[local_130];
      local_130 = local_130 + 1;
    } while (local_130 != uVar5 << 1);
    puVar2 = puVar2 + local_130;
  }
  if (param_4 == 1) {
    puVar2 = puVar2 + 1;
  }
  param_1[0xe] = (uint)puVar2;
  if (param_4 == 1) {
    __gnu_Unwind_Restore_VFP(local_a0);
  }
  else {
    if (uVar6 < 0x10) {
      __gnu_Unwind_Restore_VFP_D(local_a0);
    }
    if (uVar5 != 0) {
      __gnu_Unwind_Restore_VFP_D_16_to_31(auStack_120);
    }
  }
  return 0;
}


