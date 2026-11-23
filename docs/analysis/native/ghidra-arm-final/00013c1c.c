/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifSetDegrees */

uchar Java_com_alensw_jni_JniUtils_exifSetDegrees(void **arg0,void *arg1,int arg2,int arg3)

{
  __off_t _Var1;
  ssize_t sVar2;
  int extraout_r1;
  int *piVar3;
  uint uVar4;
  uint arg3_00;
  int iVar5;
  uchar uVar6;
  uchar auStack_28 [12];
  int local_1c;
  
  piVar3 = *(int **)(DAT_00013ce4 + 0x13c28);
  local_1c = *piVar3;
  if (arg2 == 0) {
    uVar6 = '\0';
    goto LAB_00013cd4;
  }
  __aeabi_idivmod(arg3 + 0x168,0x168);
  if (extraout_r1 == 0xb4) {
    uVar4 = 3;
  }
  else if (extraout_r1 == 0x10e) {
    uVar4 = 8;
  }
  else {
    uVar4 = 6;
    if (extraout_r1 != 0x5a) {
      uVar4 = 1;
    }
  }
  if (*(int *)arg2 != -1) {
    *(uint *)(arg2 + 0x14) = uVar4;
    if (*(int *)(arg2 + 0x18) != 0) {
      ExifParser::FillIntEntry((ExifParser *)arg2,0x112,3,uVar4,auStack_28);
      iVar5 = *(int *)(arg2 + 0x24) + *(int *)(arg2 + 0x18) + 6;
      _Var1 = lseek(*(int *)arg2,iVar5,0);
      uVar6 = '\0';
      if (_Var1 == iVar5) {
        sVar2 = write(*(int *)arg2,auStack_28,0xc);
        uVar6 = sVar2 == 0xc;
      }
      goto LAB_00013cd4;
    }
    uVar4 = *(uint *)(arg2 + 0x28);
    uVar6 = ExifParser::RebuildExif((void *)arg2);
    if (uVar6 != '\0') {
      arg3_00 = *(uint *)(arg2 + 0x28);
      iVar5 = 0;
      if ((uVar4 < arg3_00) && (iVar5 = arg3_00 - uVar4, uVar4 == 0)) {
        iVar5 = iVar5 + 4;
      }
      uVar6 = ExifParser::SaveExif
                        (*(int *)arg2,*(int *)(arg2 + 0x24),*(void **)(arg2 + 0x2c),arg3_00,iVar5);
      goto LAB_00013cd4;
    }
  }
  uVar6 = '\0';
LAB_00013cd4:
  if (local_1c != *piVar3) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar6;
}


