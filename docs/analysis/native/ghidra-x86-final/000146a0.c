/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifSetDegrees */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

uchar Java_com_alensw_jni_JniUtils_exifSetDegrees(void **arg0,void *arg1,int arg2,int arg3)

{
  uint __n;
  void *__buf;
  undefined *puVar1;
  uchar uVar2;
  int iVar3;
  ssize_t sVar4;
  uint uVar5;
  __off_t _Var6;
  int iVar7;
  int __offset;
  bool bVar8;
  undefined1 local_30;
  undefined1 local_2f;
  undefined1 local_2e;
  undefined1 local_2d;
  undefined1 local_2c;
  undefined1 local_2b;
  undefined1 local_2a;
  undefined1 local_29;
  undefined1 local_28;
  undefined1 local_27;
  undefined1 local_26;
  bool local_25;
  undefined1 local_24;
  undefined1 local_23;
  int local_20;
  undefined4 uStack_14;
  
  puVar1 = PTR___stack_chk_guard_0001af4c;
  uStack_14 = 0x146a9;
  local_20 = *(int *)PTR___stack_chk_guard_0001af4c;
  bVar8 = false;
  if (arg2 == 0) goto LAB_00014820;
  iVar3 = 3;
  iVar7 = (arg3 + 0x168) % 0x168;
  if ((iVar7 != 0xb4) && (iVar3 = 8, iVar7 != 0x10e)) {
    iVar3 = (uint)(iVar7 == 0x5a) * 5 + 1;
  }
  if (*(int *)arg2 != -1) {
    *(int *)(arg2 + 0x14) = iVar3;
    if (*(int *)(arg2 + 0x18) != 0) {
      local_28 = *(char *)(arg2 + 4) == '\0';
      if ((bool)local_28) {
        local_2c = 0x12;
        local_2b = 1;
        local_2a = 3;
        local_29 = 0;
        local_23 = 0;
        local_24 = (char)iVar3;
      }
      else {
        local_2c = 1;
        local_2b = 0x12;
        local_2a = 0;
        local_29 = 3;
        local_24 = 0;
        local_23 = (char)iVar3;
      }
      local_25 = !(bool)local_28;
      local_26 = 0;
      local_27 = 0;
      iVar3 = *(int *)(arg2 + 0x24) + *(int *)(arg2 + 0x18) + 6;
      _Var6 = lseek(*(int *)arg2,iVar3,0);
      bVar8 = false;
      if (iVar3 == _Var6) {
        sVar4 = write(*(int *)arg2,&local_2c,0xc);
        bVar8 = sVar4 == 0xc;
      }
      goto LAB_00014820;
    }
    uVar5 = *(uint *)(arg2 + 0x28);
    uVar2 = ExifParser::RebuildExif((void *)arg2);
    if (uVar2 != '\0') {
      __n = *(uint *)(arg2 + 0x28);
      iVar3 = 0;
      if (uVar5 < __n) {
        iVar3 = __n - uVar5;
        if (uVar5 == 0) {
          iVar3 = (__n - uVar5) + 4;
        }
      }
      __buf = *(void **)(arg2 + 0x2c);
      iVar7 = *(int *)arg2;
      if (((iVar7 != -1) && (__buf != (void *)0x0)) && (__n != 0)) {
        __offset = 2;
        if (4 < *(uint *)(arg2 + 0x24)) {
          __offset = *(uint *)(arg2 + 0x24) - 4;
        }
        if (iVar3 < 1) {
          _Var6 = lseek(iVar7,__offset,0);
          if (__offset == _Var6) goto LAB_000147b7;
        }
        else {
          uVar2 = ExifParser::GrowFile(iVar7,__offset,iVar3);
          if (uVar2 != '\0') {
LAB_000147b7:
            local_2d = (undefined1)(__n + 2);
            local_2e = (undefined1)(__n + 2 >> 8);
            local_30 = 0xff;
            local_2f = 0xe1;
            sVar4 = write(iVar7,&local_30,4);
            if (sVar4 == 4) {
              uVar5 = write(iVar7,__buf,__n);
              bVar8 = __n == uVar5;
              goto LAB_00014820;
            }
          }
        }
      }
    }
  }
  bVar8 = false;
LAB_00014820:
  if (local_20 == *(int *)puVar1) {
    return bVar8;
  }
                    /* WARNING: Subroutine does not return */
  FUN_00011750();
}


