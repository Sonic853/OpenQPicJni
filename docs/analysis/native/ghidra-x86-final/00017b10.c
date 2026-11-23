/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifDrawFrame */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

uchar Java_com_alensw_jni_JniUtils_gifDrawFrame
                (void **arg0,void *arg1,int arg2,int arg3,int arg4,void *arg5)

{
  uint uVar1;
  ushort *puVar2;
  ushort *puVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  ushort *puVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  uint uVar13;
  undefined4 *puVar14;
  undefined4 *puVar15;
  uint uVar16;
  uchar uVar17;
  uint uVar18;
  uint uVar19;
  int iVar20;
  uint uVar21;
  uint local_98;
  uint local_94;
  int local_90;
  uint local_8c;
  undefined4 *local_88;
  byte local_70;
  int local_60;
  int local_34;
  uint local_30 [2];
  int local_28;
  int local_24;
  undefined4 uStack_14;
  
  uStack_14 = 0x17b19;
  if ((((arg2 != 0) && (arg5 != (void *)0x0)) && (*(code **)PTR_s_getInfo_0001af58 != (code *)0x0))
     && ((iVar4 = (**(code **)PTR_s_getInfo_0001af58)(arg0,arg5,local_30), iVar4 == 0 &&
         (local_24 == 1)))) {
    local_34 = 0;
    if ((*(code **)PTR_s_lockPixels_0001af5c != (code *)0x0) &&
       (iVar4 = (**(code **)PTR_s_lockPixels_0001af5c)(arg0,arg5,&local_34), iVar4 == 0)) {
      uVar17 = '\0';
      if ((((arg4 != 0) && (uVar17 = '\0', local_34 != 0)) &&
          (uVar5 = *(uint *)(arg2 + 0xc), -1 < arg3)) && (arg3 < *(int *)(arg2 + 0x31))) {
        local_30[0] = uVar5 / local_30[0];
        puVar3 = (ushort *)(*(int *)(arg2 + 0x35) + arg3 * 0x28);
        uVar1 = local_30[0] - 1;
        iVar4 = arg3;
        puVar8 = puVar3;
        if ((int)local_30[0] < 2) {
          local_70 = 0;
        }
        else {
          local_70 = 0;
          do {
            local_30[0] = (int)local_30[0] >> 1;
            local_70 = local_70 + 1;
          } while (1 < (int)local_30[0]);
        }
        do {
          if (iVar4 + -1 == -1) goto LAB_00017cd7;
          puVar2 = puVar8 + -0xe;
          iVar4 = iVar4 + -1;
          puVar8 = puVar8 + -0x14;
        } while (*(int *)puVar2 == 3);
        if (*(int *)puVar2 == 2) {
LAB_00017cd7:
          if (arg3 < 1) {
            local_8c = 0;
            uVar9 = 0;
            uVar6 = *(uint *)(arg2 + 0x10);
            uVar13 = uVar6;
            uVar10 = uVar5;
          }
          else {
            puVar8 = (ushort *)(*(int *)(arg2 + 0x35) + -0x28 + arg3 * 0x28);
            local_8c = (uint)*puVar8;
            uVar9 = (uint)puVar8[1];
            uVar10 = puVar8[2] + local_8c;
            if ((int)uVar5 < (int)(puVar8[2] + local_8c)) {
              uVar10 = uVar5;
            }
            uVar6 = *(uint *)(arg2 + 0x10);
            uVar13 = puVar8[3] + uVar9;
            if ((int)uVar6 < (int)(puVar8[3] + uVar9)) {
              uVar13 = uVar6;
            }
          }
          if ((int)uVar9 < (int)uVar13) {
            do {
              if ((uVar1 == (uVar9 & uVar1)) &&
                 (puVar14 = (undefined4 *)
                            (((int)uVar9 >> (local_70 & 0x1f)) * local_28 +
                             ((int)local_8c >> (local_70 & 0x1f)) * 4 + local_34), uVar5 = local_8c,
                 (int)local_8c < (int)uVar10)) {
                do {
                  puVar15 = puVar14;
                  if (uVar1 == (uVar5 & uVar1)) {
                    puVar15 = puVar14 + 1;
                    *puVar14 = *(undefined4 *)(arg2 + 0x18);
                  }
                  uVar5 = uVar5 + 1;
                  puVar14 = puVar15;
                } while (uVar5 != uVar10);
              }
              uVar9 = uVar9 + 1;
            } while (uVar9 != uVar13);
            uVar5 = *(uint *)(arg2 + 0xc);
            uVar6 = *(uint *)(arg2 + 0x10);
          }
        }
        else {
          uVar6 = *(uint *)(arg2 + 0x10);
        }
        uVar10 = (uint)*puVar3;
        uVar18 = (uint)puVar3[2];
        uVar19 = uVar10 + uVar18;
        uVar9 = (uint)puVar3[1];
        uVar13 = uVar19;
        if ((int)uVar5 <= (int)uVar19) {
          uVar13 = uVar5;
        }
        uVar16 = (uint)puVar3[3];
        uVar11 = uVar9 + uVar16;
        if ((int)uVar6 < (int)(uVar9 + uVar16)) {
          uVar11 = uVar6;
        }
        iVar4 = uVar5 * uVar6;
        iVar12 = uVar18 * uVar16;
        if (iVar4 - iVar12 != 0 && iVar12 <= iVar4) {
          iVar4 = iVar12;
        }
        uVar5 = iVar4 + arg4;
        if (((uint)arg4 < uVar5) && ((int)uVar9 < (int)uVar11)) {
          iVar12 = 0;
          iVar4 = 0;
          local_90 = *(int *)(puVar3 + 10);
          iVar20 = 8;
          local_98 = uVar9;
          do {
            local_94 = uVar18 + arg4;
            uVar6 = uVar9 + iVar4;
            if (local_90 == 0) {
              uVar6 = local_98;
            }
            if (((int)uVar6 < (int)uVar11) && (uVar1 == (uVar1 & uVar6))) {
              local_88 = (undefined4 *)
                         (((int)uVar6 >> (local_70 & 0x1f)) * local_28 +
                         local_34 + ((int)uVar10 >> (local_70 & 0x1f)) * 4);
              local_60 = *(int *)(puVar3 + 0xe);
              if (local_60 == 0) {
                local_60 = *(int *)(arg2 + 0x21);
              }
              uVar6 = *(uint *)(puVar3 + 8);
              if ((int)uVar10 < (int)uVar13) {
                uVar7 = uVar10;
                do {
                  if (uVar1 == (uVar7 & uVar1)) {
                    uVar21 = (uint)*(byte *)((local_94 - uVar19) + uVar7);
                    if (uVar6 != uVar21) {
                      *local_88 = *(undefined4 *)(local_60 + uVar21 * 4);
                    }
                    local_88 = local_88 + 1;
                  }
                  uVar7 = uVar7 + 1;
                } while ((int)uVar7 < (int)uVar13);
                local_90 = *(int *)(puVar3 + 10);
              }
            }
            if (local_90 != 0) {
              iVar4 = iVar4 + iVar20;
              while ((int)uVar16 <= iVar4) {
                if (iVar12 != 0) {
                  iVar20 = iVar20 / 2;
                }
                iVar12 = iVar12 + 1;
                iVar4 = iVar20 / 2;
              }
            }
            local_98 = local_98 + 1;
            arg4 = local_94;
          } while ((int)local_98 < (int)uVar11 && local_94 < uVar5);
        }
        uVar17 = '\x01';
      }
      if (*(code **)PTR_s_unlockPixels_0001af60 == (code *)0x0) {
        return uVar17;
      }
      if (local_34 == 0) {
        return uVar17;
      }
      (**(code **)PTR_s_unlockPixels_0001af60)(arg0,arg5);
      return uVar17;
    }
  }
  return '\0';
}


