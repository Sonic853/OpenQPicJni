/* Ghidra pseudocode; not original source. FUN_00012b86 */

void FUN_00012b86(int param_1,undefined1 *param_2,undefined4 param_3)

{
  undefined1 uVar1;
  
  uVar1 = (undefined1)((uint)param_3 >> 8);
  if (param_1 == 0) {
    *param_2 = (char)param_3;
    param_2[1] = uVar1;
  }
  else {
    *param_2 = uVar1;
    param_2[1] = (char)param_3;
  }
  return;
}


