/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifGetInfo */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

int Java_com_alensw_jni_JniUtils_exifGetInfo(void **arg0,void *arg1,int arg2,int arg3)

{
  uint uVar1;
  uint uVar2;
  
  if (arg2 == 0) {
switchD_00013bd7_caseD_0:
    return 0;
  }
  switch(arg3) {
  default:
    goto switchD_00013bd7_caseD_0;
  case 1:
    return *(int *)(arg2 + 8);
  case 2:
    return *(int *)(arg2 + 0xc);
  case 3:
    return *(int *)(arg2 + 0x10);
  case 4:
    uVar1 = 0;
    uVar2 = *(int *)(arg2 + 0x14) - 3;
    if (uVar2 < 6) {
      return *(int *)(&DAT_00018d78 + uVar2 * 4);
    }
    break;
  case 10:
    return (uint)*(byte *)(arg2 + 5);
  case 0xb:
    uVar1 = (uint)*(byte *)(arg2 + 6);
  }
  return uVar1;
}


