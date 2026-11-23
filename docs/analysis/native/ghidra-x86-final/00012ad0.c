/* Ghidra pseudocode; not original source. RebuildExif */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */
/* ExifParser::RebuildExif() */

uchar ExifParser::RebuildExif(void *arg0)

{
  ushort uVar1;
  size_t __n;
  bool bVar2;
  char cVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  char cVar6;
  char cVar7;
  uchar uVar10;
  undefined2 uVar11;
  uint uVar12;
  void *pvVar13;
  undefined2 *puVar14;
  int iVar15;
  int iVar16;
  undefined4 *puVar17;
  undefined1 uVar19;
  undefined4 uVar18;
  int iVar20;
  int iVar21;
  int iVar22;
  undefined1 *puVar23;
  undefined4 *puVar24;
  uint uVar25;
  int local_5c;
  int *local_54;
  int local_50;
  int local_48;
  char *local_38;
  undefined2 local_2c;
  undefined2 local_2a;
  byte local_28;
  byte local_27;
  byte local_26;
  bool local_25;
  byte local_24;
  byte local_23;
  byte local_22;
  byte local_21;
  int local_20;
  undefined4 uStack_14;
  char cVar8;
  char cVar9;
  
  uStack_14 = 0x12ad9;
  local_20 = *(int *)PTR___stack_chk_guard_0001af4c;
  local_54 = *(int **)((int)arg0 + 0x30);
  if (local_54 == (int *)0x0) {
    local_54 = operator_new(0x10);
    *local_54 = 0;
    local_54[1] = 0;
    local_54[2] = 0;
    local_54[3] = 0;
    pvVar13 = calloc(8,0x10);
    local_54[3] = (int)pvVar13;
    if (pvVar13 != (void *)0x0) {
      local_54[1] = 8;
    }
  }
  local_28 = *(char *)((int)arg0 + 4) == '\0';
  if ((bool)local_28) {
    uVar12 = *(uint *)((int)arg0 + 0x14) & 0xffff;
    local_24 = (byte)uVar12;
    local_2c = 0x112;
    local_2a = 3;
    local_23 = (byte)(uVar12 >> 8);
  }
  else {
    uVar12 = *(uint *)((int)arg0 + 0x14) & 0xffff;
    local_2c = 0x1201;
    local_2a = 0x300;
    local_23 = (byte)uVar12;
    local_24 = (byte)(uVar12 >> 8);
  }
  local_25 = !(bool)local_28;
  local_26 = 0;
  local_27 = 0;
  iVar15 = local_54[2];
  iVar22 = local_54[1];
  local_50 = iVar15 + 1;
  if (iVar22 < local_50) {
    iVar15 = *local_54;
    if (((*local_54 < 1) && (iVar15 = 0x100, 0xff < iVar22)) && (iVar15 = 0x2000, iVar22 < 0x2001))
    {
      iVar15 = iVar22;
    }
    if (local_50 <= iVar22 + iVar15) {
      local_50 = iVar22 + iVar15;
    }
    pvVar13 = realloc((void *)local_54[3],local_50 << 4);
    local_54[3] = (int)pvVar13;
    if (pvVar13 == (void *)0x0) {
      local_54[1] = 0;
      local_54[2] = 0;
      uVar10 = '\0';
      goto LAB_00013202;
    }
    local_54[1] = local_50;
    iVar15 = local_54[2];
    local_50 = iVar15 + 1;
    local_54[2] = local_50;
    puVar14 = (undefined2 *)((int)pvVar13 + iVar15 * 0x10);
    uVar1 = local_2a;
  }
  else {
    local_54[2] = local_50;
    puVar14 = (undefined2 *)(local_54[3] + iVar15 * 0x10);
    uVar1 = local_2a;
  }
  local_2a = uVar1;
  if (puVar14 != (undefined2 *)0x0) {
    cVar3 = *(char *)((int)arg0 + 4);
    if (cVar3 == '\0') {
      *puVar14 = local_2c;
      puVar14[1] = uVar1;
      uVar12 = (uint)local_25 << 0x18 | (uint)local_26 << 0x10 | (uint)local_28 |
               (uint)local_27 << 8;
    }
    else {
      local_2c._1_1_ = (undefined1)((ushort)local_2c >> 8);
      *puVar14 = CONCAT11((undefined1)local_2c,local_2c._1_1_);
      local_2a._0_1_ = (undefined1)uVar1;
      local_2a._1_1_ = (undefined1)(uVar1 >> 8);
      puVar14[1] = CONCAT11((undefined1)local_2a,local_2a._1_1_);
      uVar12 = (uint)local_28 << 0x18 | (uint)local_27 << 0x10 | (uint)local_25 |
               (uint)local_26 << 8;
      uVar1 = CONCAT11((undefined1)local_2a,local_2a._1_1_);
    }
    *(uint *)(puVar14 + 2) = uVar12;
    if ((ushort)(uVar1 - 1) < 0xc) {
      uVar1 = *(ushort *)(&DAT_00018d90 + (uint)uVar1 * 2);
      *(uint *)(puVar14 + 4) = uVar1 * uVar12;
      if (uVar1 * uVar12 < 5) {
        *(byte **)(puVar14 + 6) = &local_24;
      }
      else {
        if (cVar3 == '\0') {
          uVar12 = (uint)local_21 << 0x18 | (uint)local_22 << 0x10 | (uint)local_24 |
                   (uint)local_23 << 8;
        }
        else {
          uVar12 = (uint)local_24 << 0x18 | (uint)local_23 << 0x10 | (uint)local_21 |
                   (uint)local_22 << 8;
        }
        *(uint *)(puVar14 + 6) = (int)&local_2c + uVar12;
      }
    }
    if (local_50 < 1) {
      local_5c = 0;
    }
    else {
      local_5c = 0;
      iVar15 = local_54[3];
      iVar22 = local_50 * 0x10 + iVar15;
      do {
        if (4 < *(uint *)(iVar15 + 8)) {
          local_5c = local_5c + *(uint *)(iVar15 + 8);
        }
        iVar15 = iVar15 + 0x10;
      } while (iVar15 != iVar22);
    }
    iVar15 = 2;
    do {
      iVar22 = *(int *)((int)arg0 + iVar15 * 4 + 0x30);
      if ((iVar22 != 0) && (iVar21 = *(int *)(iVar22 + 8), iVar21 != 0)) {
        local_50 = local_50 + 1;
        if (iVar21 < 1) {
          iVar22 = 0;
        }
        else {
          iVar16 = *(int *)(iVar22 + 0xc);
          iVar22 = 0;
          iVar20 = iVar21 * 0x10 + iVar16;
          do {
            if (4 < *(uint *)(iVar16 + 8)) {
              iVar22 = iVar22 + *(uint *)(iVar16 + 8);
            }
            iVar16 = iVar16 + 0x10;
          } while (iVar16 != iVar20);
        }
        local_5c = local_5c + iVar21 * 0xc + 2 + iVar22;
      }
      iVar15 = iVar15 + 1;
    } while (iVar15 != 4);
    iVar22 = local_50 * 0xc;
    iVar15 = iVar22 + 6;
    uVar12 = local_5c + 0x14 + iVar22;
    if ((*(int *)((int)arg0 + 0x1c) == 0) || (iVar21 = *(int *)((int)arg0 + 0x20), iVar21 == 0)) {
      uVar25 = *(uint *)((int)arg0 + 0x28);
      bVar2 = false;
    }
    else {
      uVar25 = *(uint *)((int)arg0 + 0x28);
      if (uVar25 < uVar12 + 0x1e + iVar21) {
        bVar2 = false;
      }
      else {
        iVar15 = iVar22 + 0x24;
        uVar12 = iVar21 + 0x32 + local_5c + iVar22;
        bVar2 = true;
      }
    }
    if (uVar12 <= uVar25) {
      uVar12 = uVar25;
    }
    puVar17 = calloc(uVar12,1);
    if (puVar17 != (undefined4 *)0x0) {
      *puVar17 = DAT_00018cf8;
      *(undefined2 *)(puVar17 + 1) = DAT_00018cfc;
      local_5c = iVar15 + 8;
      cVar3 = (-(*(char *)((int)arg0 + 4) == '\0') & 0xfcU) + 0x4d;
      *(char *)((int)puVar17 + 6) = cVar3;
      *(char *)((int)puVar17 + 7) = cVar3;
      if (*(char *)((int)arg0 + 4) == '\0') {
        *(undefined1 *)(puVar17 + 2) = 0x2a;
        *(undefined1 *)((int)puVar17 + 9) = 0;
        if (*(char *)((int)arg0 + 4) != '\0') goto LAB_0001334e;
LAB_00012dd9:
        *(undefined1 *)((int)puVar17 + 10) = 8;
        *(undefined1 *)((int)puVar17 + 0xb) = 0;
        *(undefined1 *)(puVar17 + 3) = 0;
        *(undefined1 *)((int)puVar17 + 0xd) = 0;
      }
      else {
        *(undefined1 *)(puVar17 + 2) = 0;
        *(undefined1 *)((int)puVar17 + 9) = 0x2a;
        if (*(char *)((int)arg0 + 4) == '\0') goto LAB_00012dd9;
LAB_0001334e:
        *(undefined1 *)((int)puVar17 + 10) = 0;
        *(undefined1 *)((int)puVar17 + 0xb) = 0;
        *(undefined1 *)(puVar17 + 3) = 0;
        *(undefined1 *)((int)puVar17 + 0xd) = 8;
      }
      uVar4 = (undefined1)((uint)local_50 >> 8);
      if (*(char *)((int)arg0 + 4) == '\0') {
        *(char *)((int)puVar17 + 0xe) = (char)local_50;
        *(undefined1 *)((int)puVar17 + 0xf) = uVar4;
      }
      else {
        *(char *)((int)puVar17 + 0xf) = (char)local_50;
        *(undefined1 *)((int)puVar17 + 0xe) = uVar4;
      }
      iVar15 = local_54[2];
      local_38 = (char *)(puVar17 + 4);
      if (0 < iVar15) {
        puVar24 = puVar17 + 6;
        iVar22 = 0;
        do {
          while( true ) {
            iVar21 = iVar22;
            puVar14 = (undefined2 *)(iVar21 * 0x10 + local_54[3]);
            uVar4 = (undefined1)*puVar14;
            uVar19 = (undefined1)((ushort)*puVar14 >> 8);
            if (*(char *)((int)arg0 + 4) == '\0') break;
            *(undefined1 *)((int)puVar24 + -7) = uVar4;
            *(undefined1 *)(puVar24 + -2) = uVar19;
            uVar11 = puVar14[1];
            if (*(char *)((int)arg0 + 4) != '\0') goto LAB_00012e4b;
LAB_00012ebe:
            *(char *)((int)puVar24 + -6) = (char)uVar11;
            *(char *)((int)puVar24 + -5) = (char)((ushort)uVar11 >> 8);
            uVar18 = *(undefined4 *)(puVar14 + 2);
            if (*(char *)((int)arg0 + 4) != '\0') goto LAB_00012ed0;
LAB_00012e5d:
            *(char *)(puVar24 + -1) = (char)uVar18;
            *(char *)((int)puVar24 + -3) = (char)((uint)uVar18 >> 8);
            *(char *)((int)puVar24 + -2) = (char)((uint)uVar18 >> 0x10);
            *(char *)((int)puVar24 + -1) = (char)((uint)uVar18 >> 0x18);
            if (*(uint *)(puVar14 + 4) < 5) goto LAB_00012e7c;
LAB_00012ef1:
            uVar4 = (undefined1)((uint)local_5c >> 8);
            uVar19 = (undefined1)((uint)local_5c >> 0x10);
            uVar5 = (undefined1)((uint)local_5c >> 0x18);
            if (*(char *)((int)arg0 + 4) == '\0') {
              *(char *)puVar24 = (char)local_5c;
              *(undefined1 *)((int)puVar24 + 1) = uVar4;
              *(undefined1 *)((int)puVar24 + 2) = uVar19;
              *(undefined1 *)((int)puVar24 + 3) = uVar5;
            }
            else {
              *(char *)((int)puVar24 + 3) = (char)local_5c;
              *(undefined1 *)puVar24 = uVar5;
              *(undefined1 *)((int)puVar24 + 1) = uVar19;
              *(undefined1 *)((int)puVar24 + 2) = uVar4;
            }
            puVar24 = puVar24 + 3;
            pvVar13 = (void *)((int)puVar17 + local_5c + 6);
            memcpy(pvVar13,*(void **)(puVar14 + 6),*(size_t *)(puVar14 + 4));
            local_5c = local_5c + *(int *)(puVar14 + 4);
            *(void **)(puVar14 + 6) = pvVar13;
            iVar22 = iVar21 + 1;
            if (iVar21 + 1 == iVar15) goto LAB_00012f61;
          }
          *(undefined1 *)(puVar24 + -2) = uVar4;
          *(undefined1 *)((int)puVar24 + -7) = uVar19;
          uVar11 = puVar14[1];
          if (*(char *)((int)arg0 + 4) == '\0') goto LAB_00012ebe;
LAB_00012e4b:
          *(char *)((int)puVar24 + -5) = (char)uVar11;
          *(char *)((int)puVar24 + -6) = (char)((ushort)uVar11 >> 8);
          uVar18 = *(undefined4 *)(puVar14 + 2);
          if (*(char *)((int)arg0 + 4) == '\0') goto LAB_00012e5d;
LAB_00012ed0:
          *(char *)((int)puVar24 + -1) = (char)uVar18;
          *(char *)(puVar24 + -1) = (char)((uint)uVar18 >> 0x18);
          *(char *)((int)puVar24 + -3) = (char)((uint)uVar18 >> 0x10);
          *(char *)((int)puVar24 + -2) = (char)((uint)uVar18 >> 8);
          if (4 < *(uint *)(puVar14 + 4)) goto LAB_00012ef1;
LAB_00012e7c:
          *puVar24 = **(undefined4 **)(puVar14 + 6);
          *(undefined4 **)(puVar14 + 6) = puVar24;
          puVar24 = puVar24 + 3;
          iVar22 = iVar21 + 1;
        } while (iVar21 + 1 != iVar15);
LAB_00012f61:
        local_38 = local_38 + (iVar21 + 1) * 0xc;
      }
      local_48 = 2;
      do {
        iVar15 = *(int *)((int)arg0 + local_48 * 4 + 0x30);
        if ((iVar15 != 0) && (uVar25 = *(uint *)(iVar15 + 8), uVar25 != 0)) {
          cVar3 = 'i';
          if (local_48 != 2) {
            cVar3 = '%';
          }
          cVar6 = (local_48 != 2) + -0x79;
          cVar7 = (char)((uint)local_5c >> 8);
          cVar8 = (char)((uint)local_5c >> 0x10);
          cVar9 = (char)((uint)local_5c >> 0x18);
          if (*(char *)((int)arg0 + 4) == '\0') {
            local_38[1] = cVar6;
            *local_38 = cVar3;
            if (*(char *)((int)arg0 + 4) != '\0') goto LAB_0001338b;
LAB_00012fd6:
            local_38[2] = '\x04';
            local_38[3] = '\0';
            if (*(char *)((int)arg0 + 4) == '\0') goto LAB_00012fec;
LAB_000133a1:
            local_38[4] = '\0';
            local_38[5] = '\0';
            local_38[6] = '\0';
            local_38[7] = '\x01';
            if (*(char *)((int)arg0 + 4) != '\0') goto LAB_000133bb;
LAB_00013006:
            local_38[9] = cVar7;
            local_38[10] = cVar8;
            local_38[8] = (char)local_5c;
            local_38[0xb] = cVar9;
          }
          else {
            *local_38 = cVar6;
            local_38[1] = cVar3;
            if (*(char *)((int)arg0 + 4) == '\0') goto LAB_00012fd6;
LAB_0001338b:
            local_38[2] = '\0';
            local_38[3] = '\x04';
            if (*(char *)((int)arg0 + 4) != '\0') goto LAB_000133a1;
LAB_00012fec:
            local_38[4] = '\x01';
            local_38[5] = '\0';
            local_38[6] = '\0';
            local_38[7] = '\0';
            if (*(char *)((int)arg0 + 4) == '\0') goto LAB_00013006;
LAB_000133bb:
            local_38[8] = cVar9;
            local_38[9] = cVar8;
            local_38[0xb] = (char)local_5c;
            local_38[10] = cVar7;
          }
          local_38 = local_38 + 0xc;
          puVar23 = (undefined1 *)((int)puVar17 + local_5c + 6);
          uVar4 = (undefined1)(uVar25 & 0xffff);
          uVar19 = (undefined1)((uVar25 & 0xffff) >> 8);
          if (*(char *)((int)arg0 + 4) == '\0') {
            *puVar23 = uVar4;
            puVar23[1] = uVar19;
          }
          else {
            puVar23[1] = uVar4;
            *puVar23 = uVar19;
          }
          local_5c = local_5c + 2 + uVar25 * 0xc;
          iVar22 = *(int *)(iVar15 + 8);
          if (0 < iVar22) {
            puVar24 = (undefined4 *)(puVar23 + 10);
            iVar21 = 0;
            do {
              while( true ) {
                puVar14 = (undefined2 *)(iVar21 * 0x10 + *(int *)(iVar15 + 0xc));
                uVar4 = (undefined1)*puVar14;
                uVar19 = (undefined1)((ushort)*puVar14 >> 8);
                if (*(char *)((int)arg0 + 4) == '\0') break;
                *(undefined1 *)((int)puVar24 + -7) = uVar4;
                *(undefined1 *)(puVar24 + -2) = uVar19;
                uVar11 = puVar14[1];
                if (*(char *)((int)arg0 + 4) != '\0') goto LAB_00013093;
LAB_00013106:
                *(char *)((int)puVar24 + -6) = (char)uVar11;
                *(char *)((int)puVar24 + -5) = (char)((ushort)uVar11 >> 8);
                uVar18 = *(undefined4 *)(puVar14 + 2);
                if (*(char *)((int)arg0 + 4) != '\0') goto LAB_00013118;
LAB_000130a5:
                *(char *)(puVar24 + -1) = (char)uVar18;
                *(char *)((int)puVar24 + -3) = (char)((uint)uVar18 >> 8);
                *(char *)((int)puVar24 + -2) = (char)((uint)uVar18 >> 0x10);
                *(char *)((int)puVar24 + -1) = (char)((uint)uVar18 >> 0x18);
                if (*(uint *)(puVar14 + 4) < 5) goto LAB_000130c4;
LAB_00013139:
                uVar4 = (undefined1)((uint)local_5c >> 8);
                uVar19 = (undefined1)((uint)local_5c >> 0x10);
                uVar5 = (undefined1)((uint)local_5c >> 0x18);
                if (*(char *)((int)arg0 + 4) == '\0') {
                  *(char *)puVar24 = (char)local_5c;
                  *(undefined1 *)((int)puVar24 + 1) = uVar4;
                  *(undefined1 *)((int)puVar24 + 2) = uVar19;
                  *(undefined1 *)((int)puVar24 + 3) = uVar5;
                }
                else {
                  *(char *)((int)puVar24 + 3) = (char)local_5c;
                  *(undefined1 *)puVar24 = uVar5;
                  *(undefined1 *)((int)puVar24 + 1) = uVar19;
                  *(undefined1 *)((int)puVar24 + 2) = uVar4;
                }
                iVar21 = iVar21 + 1;
                puVar24 = puVar24 + 3;
                pvVar13 = (void *)((int)puVar17 + local_5c + 6);
                memcpy(pvVar13,*(void **)(puVar14 + 6),*(size_t *)(puVar14 + 4));
                local_5c = local_5c + *(int *)(puVar14 + 4);
                *(void **)(puVar14 + 6) = pvVar13;
                if (iVar21 == iVar22) goto LAB_000131ab;
              }
              *(undefined1 *)(puVar24 + -2) = uVar4;
              *(undefined1 *)((int)puVar24 + -7) = uVar19;
              uVar11 = puVar14[1];
              if (*(char *)((int)arg0 + 4) == '\0') goto LAB_00013106;
LAB_00013093:
              *(char *)((int)puVar24 + -5) = (char)uVar11;
              *(char *)((int)puVar24 + -6) = (char)((ushort)uVar11 >> 8);
              uVar18 = *(undefined4 *)(puVar14 + 2);
              if (*(char *)((int)arg0 + 4) == '\0') goto LAB_000130a5;
LAB_00013118:
              *(char *)((int)puVar24 + -1) = (char)uVar18;
              *(char *)(puVar24 + -1) = (char)((uint)uVar18 >> 0x18);
              *(char *)((int)puVar24 + -3) = (char)((uint)uVar18 >> 0x10);
              *(char *)((int)puVar24 + -2) = (char)((uint)uVar18 >> 8);
              if (4 < *(uint *)(puVar14 + 4)) goto LAB_00013139;
LAB_000130c4:
              iVar21 = iVar21 + 1;
              *puVar24 = **(undefined4 **)(puVar14 + 6);
              *(undefined4 **)(puVar14 + 6) = puVar24;
              puVar24 = puVar24 + 3;
            } while (iVar21 != iVar22);
          }
        }
LAB_000131ab:
        local_48 = local_48 + 1;
      } while (local_48 != 4);
      if (bVar2) {
        cVar3 = (char)((uint)local_5c >> 8);
        cVar6 = (char)((uint)local_5c >> 0x10);
        cVar7 = (char)((uint)local_5c >> 0x18);
        if (*(char *)((int)arg0 + 4) == '\0') {
          *local_38 = (char)local_5c;
          local_38[1] = cVar3;
          local_38[2] = cVar6;
          local_38[3] = cVar7;
        }
        else {
          *local_38 = cVar7;
          local_38[1] = cVar6;
          local_38[3] = (char)local_5c;
          local_38[2] = cVar3;
        }
        puVar23 = (undefined1 *)((int)puVar17 + local_5c + 6);
        if (*(char *)((int)arg0 + 4) == '\0') {
          *puVar23 = 2;
          puVar23[1] = 0;
        }
        else {
          *puVar23 = 0;
          puVar23[1] = 2;
        }
        iVar15 = local_5c + 0x1a;
        if (*(char *)((int)arg0 + 4) == '\0') {
          puVar23[2] = 1;
          puVar23[3] = 2;
        }
        else {
          puVar23[2] = 2;
          puVar23[3] = 1;
        }
        if (*(char *)((int)arg0 + 4) == '\0') {
          puVar23[4] = 4;
          puVar23[5] = 0;
        }
        else {
          puVar23[4] = 0;
          puVar23[5] = 4;
        }
        if (*(char *)((int)arg0 + 4) == '\0') {
          puVar23[6] = 1;
          puVar23[7] = 0;
          puVar23[8] = 0;
          puVar23[9] = 0;
        }
        else {
          puVar23[6] = 0;
          puVar23[7] = 0;
          puVar23[8] = 0;
          puVar23[9] = 1;
        }
        uVar4 = (undefined1)((uint)iVar15 >> 8);
        uVar19 = (undefined1)((uint)iVar15 >> 0x10);
        uVar5 = (undefined1)((uint)iVar15 >> 0x18);
        if (*(char *)((int)arg0 + 4) == '\0') {
          puVar23[10] = (char)iVar15;
          puVar23[0xb] = uVar4;
          puVar23[0xc] = uVar19;
          puVar23[0xd] = uVar5;
        }
        else {
          puVar23[10] = uVar5;
          puVar23[0xb] = uVar19;
          puVar23[0xc] = uVar4;
          puVar23[0xd] = (char)iVar15;
        }
        __n = *(size_t *)((int)arg0 + 0x20);
        puVar23[0xe] = 2;
        puVar23[0xf] = 2;
        if (*(char *)((int)arg0 + 4) == '\0') {
          puVar23[0x10] = 4;
          puVar23[0x11] = 0;
        }
        else {
          puVar23[0x10] = 0;
          puVar23[0x11] = 4;
        }
        if (*(char *)((int)arg0 + 4) == '\0') {
          puVar23[0x12] = 1;
          puVar23[0x13] = 0;
          puVar23[0x14] = 0;
          puVar23[0x15] = 0;
        }
        else {
          puVar23[0x12] = 0;
          puVar23[0x13] = 0;
          puVar23[0x14] = 0;
          puVar23[0x15] = 1;
        }
        uVar4 = (undefined1)(__n >> 8);
        uVar19 = (undefined1)(__n >> 0x10);
        uVar5 = (undefined1)(__n >> 0x18);
        if (*(char *)((int)arg0 + 4) == '\0') {
          puVar23[0x16] = (char)__n;
          puVar23[0x17] = uVar4;
          puVar23[0x18] = uVar19;
          puVar23[0x19] = uVar5;
        }
        else {
          puVar23[0x19] = (char)__n;
          puVar23[0x16] = uVar5;
          puVar23[0x17] = uVar19;
          puVar23[0x18] = uVar4;
        }
        pvVar13 = (void *)0x0;
        if (*(int *)((int)arg0 + 0x1c) != 0) {
          pvVar13 = (void *)(*(int *)((int)arg0 + 0x2c) + *(int *)((int)arg0 + 0x1c) + 6);
        }
        memcpy((void *)((int)puVar17 + local_5c + 0x20),pvVar13,__n);
        *(int *)((int)arg0 + 0x1c) = iVar15;
      }
      else {
        *(undefined4 *)((int)arg0 + 0x1c) = 0;
        *(undefined4 *)((int)arg0 + 0x20) = 0;
      }
      if (*(void **)((int)arg0 + 0x2c) != (void *)0x0) {
        free(*(void **)((int)arg0 + 0x2c));
      }
      *(undefined4 **)((int)arg0 + 0x2c) = puVar17;
      *(uint *)((int)arg0 + 0x28) = uVar12;
      uVar10 = '\x01';
      goto LAB_00013202;
    }
  }
  uVar10 = '\0';
LAB_00013202:
  if (local_20 == *(int *)PTR___stack_chk_guard_0001af4c) {
    return uVar10;
  }
                    /* WARNING: Subroutine does not return */
  FUN_00011750();
}


