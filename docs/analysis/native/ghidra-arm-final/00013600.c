/* Ghidra pseudocode; not original source. OpenFD */

/* ExifParser::OpenFD(int, bool) */

uchar ExifParser::OpenFD(void *arg0,int arg1,uchar arg2)

{
  uint uVar1;
  ssize_t sVar2;
  void *pvVar3;
  byte bVar4;
  uchar uVar5;
  int iVar6;
  __off_t _Var7;
  int iVar8;
  int *piVar9;
  int local_40;
  char local_30;
  char local_2f;
  byte local_2c;
  byte local_2b [3];
  undefined1 local_28;
  undefined1 local_27;
  undefined1 uStack_24;
  undefined1 local_23;
  undefined1 local_22;
  undefined1 local_21;
  undefined1 local_20;
  byte local_1f;
  char local_1d;
  int local_1c;
  
  piVar9 = *(int **)(DAT_000137d4 + 0x1360c);
  local_1c = *piVar9;
  uVar1 = lseek(arg1,0,1);
  sVar2 = read(arg1,&local_30,2);
  uVar5 = '\0';
  if (((sVar2 == 2) && (local_30 == -1)) && (local_2f == -0x28)) {
    _Var7 = (uVar1 & -(uint)(uVar1 != 0xffffffff)) + 2;
    local_40 = 0x41;
    uVar5 = '\0';
    do {
      local_2c = 0;
      local_2b[0] = 0xff;
      iVar6 = _Var7;
      do {
        iVar8 = iVar6;
        sVar2 = read(arg1,local_2b,1);
        if (sVar2 != 1) goto LAB_0001369e;
        iVar6 = iVar8 + 1;
        if ((local_2c == 0xff) && (local_2b[0] != 0xff)) break;
        local_2c = local_2b[0];
      } while (iVar6 != _Var7 + 0x10);
      if (((local_2c != 0xff) || (local_2b[0] == 0xff)) ||
         (sVar2 = read(arg1,&local_28,2), sVar2 != 2)) {
LAB_0001369e:
        *(undefined4 *)((int)arg0 + 0x14) = 0;
        break;
      }
      iVar8 = iVar8 + 3;
      if (CONCAT11(local_28,local_27) < 2) goto LAB_0001369e;
      uVar1 = (uint)(ushort)(CONCAT11(local_28,local_27) - 2);
      if (local_2b[0] < 0xcc) {
        if (local_2b[0] < 0xc9) {
          if (local_2b[0] < 0xc0) goto LAB_000137aa;
          if (0xc3 < local_2b[0]) {
            bVar4 = local_2b[0] + 0x3b;
            goto LAB_0001373e;
          }
        }
LAB_0001375c:
        if ((uVar1 < 8) || (sVar2 = read(arg1,&uStack_24,8), sVar2 != 8)) goto LAB_0001369e;
        *(uint *)((int)arg0 + 0xc) = (uint)CONCAT11(local_23,local_22);
        *(uint *)((int)arg0 + 8) = (uint)CONCAT11(local_21,local_20);
        *(uint *)((int)arg0 + 0x10) = (uint)local_1f;
        *(bool *)((int)arg0 + 6) = 1 < local_1f || local_1d == '\x11';
        uVar5 = '\x01';
      }
      else {
        if (local_2b[0] == 0xda) break;
        if (local_2b[0] < 0xdb) {
          bVar4 = local_2b[0] + 0x33;
LAB_0001373e:
          if (bVar4 < 3) goto LAB_0001375c;
        }
        else if (local_2b[0] == 0xe1) {
          ParseExifOrXmp(arg0,arg1,uVar1,iVar8);
        }
      }
LAB_000137aa:
      iVar8 = iVar8 + uVar1;
      _Var7 = lseek(arg1,iVar8,0);
      if (_Var7 != iVar8) goto LAB_0001369e;
      local_40 = local_40 + -1;
    } while (local_40 != 0);
    pvVar3 = FindTag(arg0,0x110,0);
    if ((((pvVar3 != (void *)0x0) && (7 < *(uint *)((int)pvVar3 + 8))) &&
        (iVar6 = FUN_00012b3c(*(undefined4 *)((int)pvVar3 + 0xc),*(uint *)((int)pvVar3 + 8),
                              DAT_000137d8 + 0x136c2,8), iVar6 == 0)) &&
       (iVar6 = CheckS3MiniPhotoEOI((int)arg0), iVar6 == 0)) {
      *(undefined1 *)((int)arg0 + 6) = 0;
    }
    iVar6 = dup(arg1);
    *(int *)arg0 = iVar6;
  }
  if (local_1c != *piVar9) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar5;
}


