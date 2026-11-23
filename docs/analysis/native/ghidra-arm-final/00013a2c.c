/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifGetInfo */

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00013a38) */
/* WARNING: Removing unreachable block (ram,0x00013a38) */

int Java_com_alensw_jni_JniUtils_exifGetInfo(void **arg0,void *arg1,int arg2,int arg3)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = 0;
  if (arg2 != 0) {
    switch(arg3) {
    case 1:
      uVar1 = *(uint *)(arg2 + 8);
      break;
    case 2:
      uVar1 = *(uint *)(arg2 + 0xc);
      break;
    case 3:
      uVar1 = *(uint *)(arg2 + 0x10);
      break;
    case 4:
      uVar1 = 0;
      uVar2 = *(int *)(arg2 + 0x14) - 3;
      if (uVar2 < 6) {
        uVar1 = (uint)*(short *)(DAT_00013a7c + uVar2 * 2 + 0x13aaa);
      }
      break;
    default:
      uVar1 = 0;
      break;
    case 10:
      uVar1 = (uint)*(byte *)(arg2 + 5);
      break;
    case 0xb:
      uVar1 = (uint)*(byte *)(arg2 + 6);
    }
  }
  return uVar1;
}


