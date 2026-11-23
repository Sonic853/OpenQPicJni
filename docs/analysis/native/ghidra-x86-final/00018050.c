/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifDrawFrame2 */

uchar Java_com_alensw_jni_JniUtils_gifDrawFrame2
                (void **arg0,void *arg1,int arg2,int arg3,int arg4,void *arg5,int arg6)

{
  ushort *puVar1;
  ushort *puVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  ushort *puVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  int iVar14;
  uint uVar15;
  undefined4 *puVar16;
  uint uVar17;
  uchar uVar18;
  uint uVar19;
  uint uVar20;
  int iVar21;
  uint uVar22;
  uint local_6c;
  uint local_68;
  uint local_64;
  undefined4 *local_5c;
  byte local_40;
  int local_30;
  
  uVar18 = '\0';
  if ((arg2 == 0) || (iVar3 = (**(code **)((int)*arg0 + 0x378))(arg0,arg5,0), iVar3 == 0)) {
    return '\0';
  }
  if (((arg4 != 0) && (uVar7 = *(uint *)(arg2 + 0xc), -1 < arg3)) && (arg3 < *(int *)(arg2 + 0x31)))
  {
    puVar2 = (ushort *)(*(int *)(arg2 + 0x35) + arg3 * 0x28);
    uVar4 = arg6 - 1;
    if (arg6 < 2) {
      local_40 = 0;
    }
    else {
      local_40 = 0;
      iVar5 = arg6;
      do {
        iVar5 = iVar5 >> 1;
        local_40 = local_40 + 1;
      } while (1 < iVar5);
    }
    iVar6 = ((int)uVar7 / arg6) * 4;
    iVar5 = arg3;
    puVar10 = puVar2;
    do {
      iVar5 = iVar5 + -1;
      if (iVar5 == -1) goto LAB_000181a7;
      puVar1 = puVar10 + -0xe;
      puVar10 = puVar10 + -0x14;
    } while (*(int *)puVar1 == 3);
    if (*(int *)puVar1 == 2) {
LAB_000181a7:
      if (arg3 < 1) {
        local_64 = 0;
        uVar11 = 0;
        uVar8 = *(uint *)(arg2 + 0x10);
        uVar15 = uVar8;
        uVar12 = uVar7;
      }
      else {
        puVar10 = (ushort *)(*(int *)(arg2 + 0x35) + -0x28 + arg3 * 0x28);
        local_64 = (uint)*puVar10;
        uVar11 = (uint)puVar10[1];
        uVar12 = puVar10[2] + local_64;
        if ((int)uVar7 < (int)(puVar10[2] + local_64)) {
          uVar12 = uVar7;
        }
        uVar8 = *(uint *)(arg2 + 0x10);
        uVar15 = puVar10[3] + uVar11;
        if ((int)uVar8 < (int)(puVar10[3] + uVar11)) {
          uVar15 = uVar8;
        }
      }
      if ((int)uVar11 < (int)uVar15) {
        do {
          if ((uVar4 == (uVar11 & uVar4)) &&
             (puVar16 = (undefined4 *)
                        (((int)uVar11 >> (local_40 & 0x1f)) * iVar6 +
                         ((int)local_64 >> (local_40 & 0x1f)) * 4 + iVar3), uVar7 = local_64,
             (int)local_64 < (int)uVar12)) {
            do {
              while (uVar4 == (uVar7 & uVar4)) {
                uVar7 = uVar7 + 1;
                *puVar16 = *(undefined4 *)(arg2 + 0x18);
                puVar16 = puVar16 + 1;
                if (uVar7 == uVar12) goto LAB_00018210;
              }
              uVar7 = uVar7 + 1;
            } while (uVar7 != uVar12);
          }
LAB_00018210:
          uVar11 = uVar11 + 1;
        } while (uVar11 != uVar15);
        uVar7 = *(uint *)(arg2 + 0xc);
        uVar8 = *(uint *)(arg2 + 0x10);
      }
    }
    else {
      uVar8 = *(uint *)(arg2 + 0x10);
    }
    uVar12 = (uint)*puVar2;
    uVar19 = (uint)puVar2[2];
    uVar20 = uVar12 + uVar19;
    uVar11 = (uint)puVar2[1];
    uVar15 = uVar20;
    if ((int)uVar7 <= (int)uVar20) {
      uVar15 = uVar7;
    }
    uVar17 = (uint)puVar2[3];
    uVar13 = uVar11 + uVar17;
    if ((int)uVar8 < (int)(uVar11 + uVar17)) {
      uVar13 = uVar8;
    }
    iVar5 = uVar7 * uVar8;
    iVar14 = uVar19 * uVar17;
    if (iVar5 - iVar14 != 0 && iVar14 <= iVar5) {
      iVar5 = iVar14;
    }
    uVar7 = iVar5 + arg4;
    if (((uint)arg4 < uVar7) && ((int)uVar11 < (int)uVar13)) {
      iVar14 = 0;
      iVar5 = 0;
      local_64 = *(uint *)(puVar2 + 10);
      iVar21 = 8;
      local_6c = uVar11;
      do {
        local_68 = uVar19 + arg4;
        uVar8 = uVar11 + iVar5;
        if (local_64 == 0) {
          uVar8 = local_6c;
        }
        if (((int)uVar8 < (int)uVar13) && (uVar4 == (uVar4 & uVar8))) {
          local_5c = (undefined4 *)
                     (((int)uVar8 >> (local_40 & 0x1f)) * iVar6 +
                     iVar3 + ((int)uVar12 >> (local_40 & 0x1f)) * 4);
          local_30 = *(int *)(puVar2 + 0xe);
          if (local_30 == 0) {
            local_30 = *(int *)(arg2 + 0x21);
          }
          uVar8 = *(uint *)(puVar2 + 8);
          if ((int)uVar12 < (int)uVar15) {
            uVar9 = uVar12;
            do {
              if (uVar4 == (uVar9 & uVar4)) {
                uVar22 = (uint)*(byte *)((local_68 - uVar20) + uVar9);
                if (uVar8 != uVar22) {
                  *local_5c = *(undefined4 *)(local_30 + uVar22 * 4);
                }
                local_5c = local_5c + 1;
              }
              uVar9 = uVar9 + 1;
            } while ((int)uVar9 < (int)uVar15);
            local_64 = *(uint *)(puVar2 + 10);
          }
        }
        if (local_64 != 0) {
          iVar5 = iVar5 + iVar21;
          while ((int)uVar17 <= iVar5) {
            if (iVar14 != 0) {
              iVar21 = iVar21 / 2;
            }
            iVar14 = iVar14 + 1;
            iVar5 = iVar21 / 2;
          }
        }
        local_6c = local_6c + 1;
        arg4 = local_68;
      } while ((int)local_6c < (int)uVar13 && local_68 < uVar7);
    }
    uVar18 = '\x01';
  }
  (**(code **)((int)*arg0 + 0x37c))(arg0,arg5,iVar3,0);
  return uVar18;
}


