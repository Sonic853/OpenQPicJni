/* Ghidra pseudocode; not original source. FindNextFrame */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */
/* GifImage::FindNextFrame() */

uchar GifImage::FindNextFrame(void *arg0)

{
  undefined2 *puVar1;
  char cVar2;
  byte bVar3;
  bool bVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined2 uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  uint uVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  uint *puVar16;
  undefined4 uVar17;
  uint uVar18;
  uint uVar19;
  int iVar20;
  int iVar21;
  byte *pbVar22;
  undefined4 *puVar23;
  int local_74;
  uint local_70;
  uint local_6c;
  int iStack_68;
  void *pvStack_50;
  undefined4 local_44;
  undefined2 uStack_40;
  undefined2 uStack_3e;
  int local_3c;
  int iStack_38;
  uint local_34;
  uint uStack_30;
  int iStack_2c;
  uint *puStack_28;
  int iStack_24;
  int iStack_20;
  undefined4 uStack_14;
  
  uStack_14 = 0x16880;
  bVar4 = false;
  puVar23 = &local_44;
  for (iVar14 = 10; iVar14 != 0; iVar14 = iVar14 + -1) {
    *puVar23 = 0;
    puVar23 = puVar23 + 1;
  }
  local_3c = 100;
  local_34 = 0xffffffff;
  uVar19 = *(uint *)((int)arg0 + 8);
LAB_000168c0:
  uVar12 = *(uint *)((int)arg0 + 4);
  if (uVar12 <= uVar19) goto LAB_00016a6e;
LAB_000168cb:
  iVar14 = *(int *)arg0;
  cVar2 = *(char *)(iVar14 + uVar19);
  if (cVar2 == ',') {
    local_74 = 5;
LAB_00017040:
    uVar17 = 5;
    goto LAB_00016911;
  }
  if (cVar2 == ';') {
    local_74 = 6;
LAB_00017058:
    uVar17 = 6;
    goto LAB_00016915;
  }
  if (cVar2 == '!') {
    local_74 = 0;
    if (uVar19 + 1 < uVar12) {
      bVar3 = *(byte *)(iVar14 + 1 + uVar19);
      if (bVar3 == 0xf9) {
        local_74 = 3;
      }
      else if (bVar3 < 0xfa) {
        local_74 = 4;
        if (bVar3 != 1) {
          local_74 = 0;
        }
      }
      else {
        local_74 = 2;
        if ((bVar3 != 0xfe) && (local_74 = 1, bVar3 != 0xff)) {
          local_74 = 0;
        }
      }
    }
  }
  else {
    local_74 = 0;
    if (cVar2 == ',') goto LAB_00017040;
    if (cVar2 == ';') goto LAB_00017058;
    if (cVar2 != '!') goto LAB_0001690f;
  }
  local_70 = uVar19 + 1;
  if (local_70 < uVar12) {
    bVar3 = *(byte *)(iVar14 + local_70);
    if (bVar3 == 0xf9) {
      uVar17 = 3;
      goto LAB_00016915;
    }
    if (bVar3 < 0xfa) {
      uVar17 = 4;
      if (bVar3 == 1) goto LAB_00016915;
    }
    else {
      if (bVar3 == 0xfe) {
        uVar17 = 2;
        goto LAB_00016915;
      }
      uVar17 = 1;
      if (bVar3 == 0xff) goto LAB_00016911;
    }
  }
LAB_0001690f:
  do {
    uVar17 = 0;
LAB_00016911:
    if (uVar12 <= uVar19) {
      return '\0';
    }
LAB_00016915:
                    /* WARNING: Switch is manually overridden */
    switch(uVar17) {
    case 0:
      goto override_jmp_0001691f_case_0;
    case 1:
      uVar15 = uVar19 + 0xe;
      if (uVar12 <= uVar15) {
        return '\0';
      }
      bVar3 = *(byte *)(*(int *)arg0 + 0xe + uVar19);
      uVar18 = uVar15;
      if (bVar3 == 0) {
        return '\0';
      }
      do {
        uVar18 = uVar18 + bVar3 + 1;
        if (uVar12 <= uVar18) break;
        bVar3 = *(byte *)(*(int *)arg0 + uVar18);
      } while (bVar3 != 0);
      if (uVar18 <= uVar15) {
        return '\0';
      }
      if ((int)((uVar18 - uVar19) + -0xd) < 1) {
        return '\0';
      }
      local_70 = (uVar18 - uVar19) + 1;
      break;
    case 2:
      uVar15 = uVar19 + 2;
      if (uVar12 <= uVar15) {
        return '\0';
      }
      bVar3 = *(byte *)(*(int *)arg0 + 2 + uVar19);
      uVar18 = uVar15;
      if (bVar3 == 0) {
        return '\0';
      }
      do {
        uVar18 = uVar18 + bVar3 + 1;
        if (uVar12 <= uVar18) break;
        bVar3 = *(byte *)(*(int *)arg0 + uVar18);
      } while (bVar3 != 0);
      if (uVar18 <= uVar15) {
        return '\0';
      }
      if ((int)(uVar18 + ~uVar19) < 1) {
        return '\0';
      }
      local_70 = uVar18 + ~uVar19 + 2;
      break;
    case 3:
      local_70 = 8;
      goto joined_r0x0001698d;
    case 4:
      uVar15 = uVar19 + 0xf;
      if (uVar12 <= uVar15) {
        return '\0';
      }
      bVar3 = *(byte *)(*(int *)arg0 + 0xf + uVar19);
      uVar18 = uVar15;
      if (bVar3 == 0) {
        return '\0';
      }
      do {
        uVar18 = uVar18 + bVar3 + 1;
        if (uVar12 <= uVar18) break;
        bVar3 = *(byte *)(*(int *)arg0 + uVar18);
      } while (bVar3 != 0);
      if (uVar18 <= uVar15) {
        return '\0';
      }
      iVar14 = uVar18 + (-0xe - uVar19);
      if (iVar14 < 1) {
        return '\0';
      }
      local_70 = iVar14 + 0xf;
      break;
    case 5:
      iVar14 = *(int *)arg0;
      bVar3 = *(byte *)(iVar14 + 9 + uVar19);
      iVar21 = ((int)(uint)bVar3 >> 7) * 3 << (bVar3 & 7) + 1;
      uVar15 = iVar21 + uVar19 + 0xb;
      if (uVar12 <= uVar15) {
        return '\0';
      }
      bVar3 = *(byte *)(iVar14 + uVar15);
      uVar18 = uVar15;
      if (bVar3 == 0) {
        return '\0';
      }
      do {
        uVar18 = uVar18 + bVar3 + 1;
        if (uVar12 <= uVar18) break;
        bVar3 = *(byte *)(iVar14 + uVar18);
      } while (bVar3 != 0);
      if (uVar18 <= uVar15) {
        return '\0';
      }
      iVar14 = (uVar18 - uVar15) + 1;
      if (iVar14 < 1) {
        return '\0';
      }
      local_70 = iVar21 + iVar14 + 0xb;
      break;
    case 6:
      local_70 = 1;
      goto joined_r0x0001698d;
    }
    if ((int)local_70 < 1) {
override_jmp_0001691f_case_0:
      return '\0';
    }
joined_r0x0001698d:
    if (local_74 == 3) {
      local_3c = 100;
      iVar14 = *(int *)arg0 + uVar19;
      if (1 < *(ushort *)(iVar14 + 4)) {
        local_3c = (uint)*(ushort *)(iVar14 + 4) * 10;
      }
      iStack_38 = (int)(*(byte *)(iVar14 + 3) & 0x1c) >> 2;
      local_34 = 0xffffffff;
      if ((*(byte *)(iVar14 + 3) & 1) != 0) {
        local_34 = (uint)*(byte *)(iVar14 + 6);
      }
LAB_00016b8c:
      if (uVar19 < uVar12) goto LAB_0001699e;
      goto LAB_000169bf;
    }
    if (local_74 == 5) {
      iVar14 = *(int *)arg0;
      iVar21 = uVar19 + iVar14;
      local_44._0_2_ = *(undefined2 *)(iVar21 + 1);
      local_44._2_2_ = *(undefined2 *)(iVar21 + 3);
      uStack_40 = *(undefined2 *)(iVar21 + 5);
      uStack_3e = *(undefined2 *)(iVar21 + 7);
      uVar19 = (uint)*(byte *)(iVar21 + 9);
      if ((int)uVar19 >> 7 == 0) {
        iVar13 = 10;
        iStack_2c = 0;
        puStack_28 = (uint *)0x0;
        iStack_68 = 0;
        local_6c = uVar12;
      }
      else {
        iStack_68 = ((int)uVar19 >> 7) << (*(byte *)(iVar21 + 9) & 7) + 1;
        pbVar22 = (byte *)(iVar21 + 10);
        if ((byte *)(uVar12 + iVar14) < pbVar22 + iStack_68 * 3) {
          return '\0';
        }
        iStack_2c = iStack_68;
        puStack_28 = malloc(iStack_68 * 4);
        if (puStack_28 == (uint *)0x0) {
          return '\0';
        }
        if (*(char *)((int)arg0 + 0x1c) == '\0') {
          iVar13 = 0;
          puVar16 = puStack_28;
          do {
            iVar13 = iVar13 + 1;
            *puVar16 = pbVar22[2] | 0xff000000 | (uint)pbVar22[1] << 8 | (uint)*pbVar22 << 0x10;
            puVar16 = puVar16 + 1;
            pbVar22 = pbVar22 + 3;
          } while (iVar13 < iStack_68);
        }
        else {
          iVar13 = 0;
          puVar16 = puStack_28;
          do {
            iVar13 = iVar13 + 1;
            *puVar16 = *pbVar22 | 0xff000000 | (uint)pbVar22[2] << 0x10 | (uint)pbVar22[1] << 8;
            puVar16 = puVar16 + 1;
            pbVar22 = pbVar22 + 3;
          } while (iVar13 < iStack_68);
        }
        local_6c = *(uint *)((int)arg0 + 4);
        uVar19 = (uint)*(byte *)(iVar21 + 9);
        iVar13 = iStack_68 * 3 + 10;
      }
      puVar16 = puStack_28;
      uVar15 = local_34;
      iVar10 = iStack_38;
      iVar9 = local_3c;
      uVar8 = uStack_3e;
      uVar7 = uStack_40;
      uVar6 = local_44._2_2_;
      uVar5 = (undefined2)local_44;
      iVar21 = iVar21 + iVar13;
      uVar19 = uVar19 >> 6 & 1;
      iStack_20 = local_70;
      if ((iVar14 + local_6c < iVar21 + local_70) &&
         (iStack_20 = (iVar14 + local_6c) - iVar21, iStack_20 < 1)) {
        return '\0';
      }
      iVar11 = iStack_20;
      iVar20 = *(int *)((int)arg0 + 0x31);
      *(int *)((int)arg0 + 0x14) = *(int *)((int)arg0 + 0x14) + local_3c;
      iVar14 = iVar20 + 1;
      iVar13 = *(int *)((int)arg0 + 0x2d);
      uStack_30 = uVar19;
      iStack_24 = iVar21;
      if (iVar13 < iVar14) {
        iVar20 = *(int *)((int)arg0 + 0x29);
        if (((*(int *)((int)arg0 + 0x29) < 1) && (iVar20 = 0x100, 0xff < iVar13)) &&
           (iVar20 = 0x2000, iVar13 < 0x2001)) {
          iVar20 = iVar13;
        }
        if (iVar14 <= iVar13 + iVar20) {
          iVar14 = iVar13 + iVar20;
        }
        pvStack_50 = realloc(*(void **)((int)arg0 + 0x35),iVar14 * 0x28);
        *(void **)((int)arg0 + 0x35) = pvStack_50;
        if (pvStack_50 == (void *)0x0) {
          *(undefined4 *)((int)arg0 + 0x2d) = 0;
          uVar19 = *(uint *)((int)arg0 + 8);
          uVar12 = *(uint *)((int)arg0 + 4);
          *(undefined4 *)((int)arg0 + 0x31) = 0;
          bVar4 = true;
          goto LAB_00016b8c;
        }
        iVar20 = *(int *)((int)arg0 + 0x31);
        *(int *)((int)arg0 + 0x2d) = iVar14;
        uVar12 = *(uint *)((int)arg0 + 4);
        local_6c = iVar20 + 1;
      }
      else {
        pvStack_50 = *(void **)((int)arg0 + 0x35);
        uVar12 = local_6c;
        local_6c = iVar14;
      }
      bVar4 = true;
      *(uint *)((int)arg0 + 0x31) = local_6c;
      puVar1 = (undefined2 *)((int)pvStack_50 + iVar20 * 0x28);
      *(uint *)(puVar1 + 10) = uVar19;
      *puVar1 = uVar5;
      *(int *)(puVar1 + 0x10) = iVar21;
      *(int *)(puVar1 + 0xc) = iStack_68;
      puVar1[1] = uVar6;
      uVar19 = *(uint *)((int)arg0 + 8);
      puVar1[2] = uVar7;
      *(uint **)(puVar1 + 0xe) = puVar16;
      puVar1[3] = uVar8;
      *(int *)(puVar1 + 0x12) = iVar11;
      *(int *)(puVar1 + 4) = iVar9;
      *(int *)(puVar1 + 6) = iVar10;
      *(uint *)(puVar1 + 8) = uVar15;
      goto LAB_00016b8c;
    }
LAB_0001699e:
    cVar2 = *(char *)(*(int *)arg0 + uVar19);
    if (cVar2 == ',') {
      uVar17 = 5;
LAB_000169c1:
      if (uVar19 < uVar12) goto LAB_000169c9;
      goto override_jmp_000169d3_case_0;
    }
    if (cVar2 == ';') {
      uVar17 = 6;
    }
    else {
      if ((cVar2 != '!') || (uVar12 <= uVar19 + 1)) goto LAB_000169bf;
      bVar3 = *(byte *)(*(int *)arg0 + 1 + uVar19);
      if (bVar3 == 0xf9) {
        uVar17 = 3;
      }
      else if (bVar3 < 0xfa) {
        uVar17 = 4;
        if (bVar3 != 1) goto LAB_000169bf;
      }
      else {
        if (bVar3 != 0xfe) {
          uVar17 = 1;
          if (bVar3 == 0xff) goto LAB_000169c1;
LAB_000169bf:
          uVar17 = 0;
          goto LAB_000169c1;
        }
        uVar17 = 2;
      }
    }
LAB_000169c9:
                    /* WARNING: Switch is manually overridden */
    switch(uVar17) {
    case 1:
      uVar15 = uVar19 + 0xe;
      if (uVar15 < uVar12) {
        bVar3 = *(byte *)(*(int *)arg0 + 0xe + uVar19);
        uVar18 = uVar15;
        if (bVar3 != 0) {
          do {
            uVar18 = uVar18 + bVar3 + 1;
            if (uVar12 <= uVar18) break;
            bVar3 = *(byte *)(*(int *)arg0 + uVar18);
          } while (bVar3 != 0);
          if ((uVar15 < uVar18) && (0 < (int)((uVar18 - uVar19) + -0xd))) {
            iVar14 = (uVar18 - uVar19) + 1;
            goto LAB_00016a4b;
          }
        }
      }
      break;
    case 2:
      uVar15 = uVar19 + 2;
      if (uVar15 < uVar12) {
        bVar3 = *(byte *)(*(int *)arg0 + 2 + uVar19);
        uVar18 = uVar15;
        if (bVar3 != 0) {
          do {
            uVar18 = uVar18 + bVar3 + 1;
            if (uVar12 <= uVar18) break;
            bVar3 = *(byte *)(*(int *)arg0 + uVar18);
          } while (bVar3 != 0);
          if ((uVar15 < uVar18) && (0 < (int)(uVar18 + ~uVar19))) {
            iVar14 = uVar18 + ~uVar19 + 2;
            goto LAB_00016a4b;
          }
        }
      }
      break;
    case 3:
      iVar14 = 8;
      goto LAB_00016d3d;
    case 4:
      uVar15 = uVar19 + 0xf;
      if (uVar15 < uVar12) {
        bVar3 = *(byte *)(*(int *)arg0 + 0xf + uVar19);
        uVar18 = uVar15;
        if (bVar3 != 0) {
          do {
            uVar18 = uVar18 + bVar3 + 1;
            if (uVar12 <= uVar18) break;
            bVar3 = *(byte *)(*(int *)arg0 + uVar18);
          } while (bVar3 != 0);
          if ((uVar15 < uVar18) && (iVar14 = uVar18 + (-0xe - uVar19), 0 < iVar14)) {
            iVar14 = iVar14 + 0xf;
            goto LAB_00016a4b;
          }
        }
      }
      break;
    case 5:
      iVar14 = *(int *)arg0;
      bVar3 = *(byte *)(iVar14 + 9 + uVar19);
      iVar21 = ((int)(uint)bVar3 >> 7) * 3 << (bVar3 & 7) + 1;
      uVar15 = iVar21 + uVar19 + 0xb;
      if ((uVar15 < uVar12) && (bVar3 = *(byte *)(iVar14 + uVar15), uVar18 = uVar15, bVar3 != 0)) {
        do {
          uVar18 = uVar18 + bVar3 + 1;
          if (uVar12 <= uVar18) break;
          bVar3 = *(byte *)(iVar14 + uVar18);
        } while (bVar3 != 0);
        if ((uVar15 < uVar18) && (iVar14 = (uVar18 - uVar15) + 1, 0 < iVar14)) {
          iVar14 = iVar14 + iVar21 + 0xb;
LAB_00016a4b:
          if (0 < iVar14) goto LAB_00016d3d;
        }
      }
      break;
    case 6:
      iVar14 = 1;
LAB_00016d3d:
      uVar19 = uVar19 + iVar14;
      *(uint *)((int)arg0 + 8) = uVar19;
      if ((uVar19 < uVar12) && (bVar4)) {
        return '\x01';
      }
      goto LAB_000168c0;
    }
override_jmp_000169d3_case_0:
    uVar19 = *(uint *)((int)arg0 + 8);
    uVar12 = *(uint *)((int)arg0 + 4);
    if (uVar19 < uVar12) goto LAB_000168cb;
LAB_00016a6e:
    local_74 = 0;
  } while( true );
}


