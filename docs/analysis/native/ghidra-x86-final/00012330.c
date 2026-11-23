/* Ghidra pseudocode; not original source. OpenFD */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */
/* ExifParser::OpenFD(int, bool) */

uchar ExifParser::OpenFD(void *arg0,int arg1,uchar arg2)

{
  int iVar1;
  bool bVar2;
  char cVar3;
  uchar uVar4;
  __off_t _Var5;
  ssize_t sVar6;
  uint __size;
  char *pcVar7;
  uint uVar8;
  char *pcVar9;
  size_t sVar10;
  char *pcVar11;
  char *pcVar12;
  int iVar13;
  char *pcVar14;
  uint uVar15;
  ushort uVar16;
  int iVar17;
  size_t __nbytes;
  short *psVar18;
  char *pcVar19;
  bool bVar20;
  int local_64;
  uchar local_59;
  char local_2e;
  char local_2d;
  char local_2c;
  char local_2b;
  undefined2 local_2a;
  undefined1 uStack_28;
  undefined1 uStack_27;
  undefined1 uStack_26;
  undefined1 uStack_25;
  undefined1 uStack_24;
  byte bStack_23;
  char cStack_21;
  int local_20;
  undefined4 uStack_14;
  
  uStack_14 = 0x12339;
  local_20 = *(int *)PTR___stack_chk_guard_0001af4c;
  _Var5 = lseek(arg1,0,1);
  if (_Var5 == -1) {
    _Var5 = 0;
  }
  sVar6 = read(arg1,&local_2e,2);
  local_59 = '\0';
  if (((sVar6 == 2) && (local_2e == -1)) && (local_2d == -0x28)) {
    iVar17 = _Var5 + 2;
    local_64 = 0x41;
    local_59 = '\0';
LAB_00012400:
    local_2c = '\0';
    local_2b = -1;
    iVar13 = iVar17;
    do {
      sVar6 = read(arg1,&local_2b,1);
      if (sVar6 != 1) goto LAB_00012560;
      iVar1 = iVar13 + 1;
      cVar3 = local_2b;
      if (local_2c == -1) {
        if (local_2b != -1) goto LAB_00012462;
        cVar3 = -1;
      }
      local_2c = cVar3;
      iVar13 = iVar1;
      if (iVar1 == iVar17 + 0x10) goto LAB_00012560;
    } while( true );
  }
  goto LAB_000123a5;
LAB_00012462:
  sVar6 = read(arg1,&local_2a,2);
  if (sVar6 != 2) goto LAB_00012560;
  if (CONCAT11((undefined1)local_2a,local_2a._1_1_) < 2) goto LAB_00012560;
  uVar16 = CONCAT11((undefined1)local_2a,local_2a._1_1_) - 2;
  if ((byte)(local_2b + 0x40U) < 0x22) {
                    /* WARNING: Switch is manually overridden */
    switch(*(undefined4 *)(&UNK_00018eb0 + (uint)(byte)(local_2b + 0x40U) * 4)) {
    case 0xffff7548:
      goto override_jmp_000124be_case_1;
    case 0xffff7578:
      goto override_jmp_000124be_case_2;
    case 0xffff75d0:
      if ((uVar16 < 8) || (sVar6 = read(arg1,&uStack_28,8), sVar6 != 8)) goto LAB_00012560;
      *(uint *)((int)arg0 + 0xc) = (uint)CONCAT11(uStack_27,uStack_26);
      *(uint *)((int)arg0 + 8) = (uint)CONCAT11(uStack_25,uStack_24);
      *(uint *)((int)arg0 + 0x10) = (uint)bStack_23;
      local_59 = '\x01';
      *(bool *)((int)arg0 + 6) = 1 < bStack_23 || cStack_21 == '\x11';
      break;
    case 0xffff75f8:
      __size = (uint)uVar16;
      if ((0xd < __size) && (pcVar7 = malloc(__size), pcVar7 != (char *)0x0)) {
        uVar15 = 0x20;
        if (__size < 0x21) {
          uVar15 = __size;
        }
        uVar8 = read(arg1,pcVar7,uVar15);
        if (uVar15 == uVar8) {
          pcVar11 = pcVar7 + uVar15;
          if (pcVar7 < pcVar11) {
            if (*pcVar7 == 'E') {
              iVar17 = 0;
              pcVar14 = "Exif";
              pcVar9 = pcVar7;
              while( true ) {
                pcVar9 = pcVar9 + 1;
                pcVar14 = pcVar14 + 1;
                if ((pcVar11 <= pcVar9) || ((char *)((int)&DAT_00018cfc + 1) < pcVar14)) break;
                iVar17 = (int)*pcVar9 - (int)*pcVar14;
                if ((iVar17 != 0) || (*pcVar14 == 0)) break;
              }
              if (iVar17 == 0) goto LAB_00012647;
            }
            if ((0x1c < uVar15) && (*pcVar7 == 'h')) {
              iVar17 = 0;
              pcVar14 = "http://ns.adobe.com/xap/1.0/";
              pcVar9 = pcVar7;
              while( true ) {
                pcVar9 = pcVar9 + 1;
                pcVar14 = pcVar14 + 1;
                if ((pcVar11 <= pcVar9) || ("" < pcVar14)) break;
                iVar17 = (int)*pcVar9 - (int)*pcVar14;
                if ((iVar17 != 0) || (*pcVar14 == 0)) break;
              }
              if (iVar17 == 0) {
                bVar2 = true;
                bVar20 = false;
                goto LAB_00012655;
              }
            }
          }
          else {
LAB_00012647:
            bVar20 = *(int *)((int)arg0 + 0x24) == 0;
            bVar2 = false;
LAB_00012655:
            __nbytes = __size - uVar15;
            if (((int)__nbytes < 1) || (sVar10 = read(arg1,pcVar11,__nbytes), __nbytes == sVar10)) {
              if (bVar20) {
                if (CONCAT11(pcVar7[6],pcVar7[7]) == 0x4d4d) {
                  *(undefined1 *)((int)arg0 + 4) = 1;
                  if (CONCAT11(pcVar7[8],pcVar7[9]) == 0x2a) {
                    uVar15 = (uint)(byte)pcVar7[10] << 0x18 | (uint)(byte)pcVar7[0xb] << 0x10 |
                             (uint)(byte)pcVar7[0xd] | (uint)(byte)pcVar7[0xc] << 8;
                    goto LAB_0001297a;
                  }
                }
                else if ((CONCAT11(pcVar7[6],pcVar7[7]) == 0x4949) &&
                        (*(undefined1 *)((int)arg0 + 4) = 0, *(short *)(pcVar7 + 8) == 0x2a)) {
                  uVar15 = (uint)(byte)pcVar7[0xd] << 0x18 | (uint)(byte)pcVar7[0xc] << 0x10 |
                           (uint)(byte)pcVar7[10] | (uint)(byte)pcVar7[0xb] << 8;
LAB_0001297a:
                  uVar4 = ParseIFD(arg0,pcVar7 + 6 + uVar15,pcVar7 + 6,pcVar7 + __size,0,0);
                  if (uVar4 != '\0') {
                    if (*(int *)((int)arg0 + 0x1c) == 0) {
                      *(undefined4 *)((int)arg0 + 0x20) = 0;
                    }
                    else {
                      uVar8 = (__size - *(int *)((int)arg0 + 0x1c)) - 6;
                      uVar15 = 0;
                      if (-1 < (int)uVar8) {
                        uVar15 = uVar8;
                      }
                      if (uVar15 < *(uint *)((int)arg0 + 0x20)) {
                        *(uint *)((int)arg0 + 0x20) = uVar15;
                      }
                    }
                    *(int *)((int)arg0 + 0x24) = iVar13 + 3;
                    *(char **)((int)arg0 + 0x2c) = pcVar7;
                    *(uint *)((int)arg0 + 0x28) = __size;
                    break;
                  }
                }
              }
              else if (((bVar2) && (*(char *)((int)arg0 + 5) == '\0')) && (0x1d < __size)) {
                pcVar11 = pcVar7 + 0x1d;
                pcVar14 = pcVar11 + (__size - 0x1d);
                if (pcVar11 < pcVar14) {
                  cVar3 = 'h';
                  pcVar9 = "http://ns.google.com/photos/1.0/panorama/";
                  pcVar19 = pcVar11;
                  do {
                    pcVar12 = "http://ns.google.com/photos/1.0/panorama/";
                    if (*pcVar11 == cVar3) {
                      if (pcVar9 == "http://ns.google.com/photos/1.0/panorama/") {
                        pcVar19 = pcVar11;
                      }
                      pcVar12 = pcVar9 + 1;
                    }
                    cVar3 = *pcVar12;
                    if (cVar3 == '\0') goto LAB_000129fe;
                    pcVar11 = pcVar11 + 1;
                    pcVar9 = pcVar12;
                  } while (pcVar11 != pcVar14);
                }
                pcVar19 = (char *)0x0;
LAB_000129fe:
                *(bool *)((int)arg0 + 5) = pcVar19 != (char *)0x0;
              }
            }
          }
          free(pcVar7);
        }
        else {
          free(pcVar7);
        }
      }
    }
  }
  else {
override_jmp_000124be_case_1:
  }
  iVar17 = (uint)uVar16 + iVar13 + 3;
  _Var5 = lseek(arg1,iVar17,0);
  if (iVar17 == _Var5) {
    local_64 = local_64 + -1;
    if (local_64 == 0) goto override_jmp_000124be_case_2;
    goto LAB_00012400;
  }
LAB_00012560:
  *(undefined4 *)((int)arg0 + 0x14) = 0;
override_jmp_000124be_case_2:
  iVar17 = *(int *)((int)arg0 + 0x30);
  if ((iVar17 != 0) && (0 < *(int *)(iVar17 + 8))) {
    psVar18 = *(short **)(iVar17 + 0xc);
    if (*psVar18 != 0x110) {
      iVar13 = 0;
      do {
        psVar18 = psVar18 + 8;
        iVar13 = iVar13 + 1;
        if (iVar13 == *(int *)(iVar17 + 8)) goto LAB_00012530;
      } while (*psVar18 != 0x110);
    }
    if (7 < *(uint *)(psVar18 + 4)) {
      pcVar11 = *(char **)(psVar18 + 6);
      pcVar7 = pcVar11 + *(uint *)(psVar18 + 4);
      if (pcVar11 < pcVar7) {
        if (*pcVar11 == 'G') {
          iVar17 = 0;
          pcVar14 = "GT-I8190";
          while( true ) {
            pcVar11 = pcVar11 + 1;
            pcVar14 = pcVar14 + 1;
            if ((pcVar7 <= pcVar11) || ("0" < pcVar14)) break;
            iVar17 = (int)*pcVar11 - (int)*pcVar14;
            if ((iVar17 != 0) || (*pcVar14 == 0)) break;
          }
          if (iVar17 == 0) goto LAB_0001278b;
        }
      }
      else {
LAB_0001278b:
        iVar17 = -0xd1a;
        while( true ) {
          local_2a = 0;
          _Var5 = lseek(arg1,iVar17,2);
          if ((_Var5 < 1) || (sVar6 = read(arg1,&local_2a,2), sVar6 != 2)) goto LAB_000127eb;
          if (local_2a == -0x2601) break;
          if ((local_2a != 0) || (iVar17 = iVar17 + -2, iVar17 == -0xd24)) goto LAB_000127eb;
        }
        local_2c = '\0';
        _Var5 = lseek(arg1,-3,1);
        if (((0 < _Var5) && (sVar6 = read(arg1,&local_2c,1), sVar6 == 1)) && (local_2c != -1))
        goto LAB_00012530;
LAB_000127eb:
        *(undefined1 *)((int)arg0 + 6) = 0;
      }
    }
  }
LAB_00012530:
  iVar17 = dup(arg1);
  *(int *)arg0 = iVar17;
LAB_000123a5:
  if (local_20 == *(int *)PTR___stack_chk_guard_0001af4c) {
    return local_59;
  }
                    /* WARNING: Subroutine does not return */
  FUN_00011750();
}


