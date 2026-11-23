/* Ghidra pseudocode; not original source. FUN_00016750 */

void FUN_00016750(int *param_1)

{
  if (-1 < *param_1 << 0x1f) {
    if (*param_1 << 0x1e < 0) {
      __gnu_Unwind_Restore_VFP_D();
    }
    else {
      __gnu_Unwind_Restore_VFP(param_1 + 0x12);
    }
  }
  if (-1 < *param_1 << 0x1d) {
    __gnu_Unwind_Restore_VFP_D_16_to_31(param_1 + 0x34);
  }
  if (-1 < *param_1 << 0x1c) {
    __gnu_Unwind_Restore_WMMXD(param_1 + 0x54);
  }
  if (-1 < *param_1 << 0x1b) {
    __gnu_Unwind_Restore_WMMXC(param_1 + 0x74);
  }
  return;
}


