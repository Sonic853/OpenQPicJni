/* Ghidra pseudocode; not original source. _Unwind_VRS_Set */

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000169d6) */
/* WARNING: Removing unreachable block (ram,0x000169d6) */

undefined4
_Unwind_VRS_Set(int param_1,undefined4 param_2,uint param_3,int param_4,undefined4 *param_5)

{
  undefined4 uVar1;
  
  switch(param_2) {
  case 0:
    uVar1 = 2;
    if ((param_4 == 0) && (param_3 < 0x10)) {
      *(undefined4 *)(param_1 + param_3 * 4 + 4) = *param_5;
      uVar1 = 0;
    }
    break;
  case 1:
  case 3:
  case 4:
    uVar1 = 1;
    break;
  default:
    uVar1 = 2;
  }
  return uVar1;
}


