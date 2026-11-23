/* Ghidra pseudocode; not original source. FUN_00012b9a */

void FUN_00012b9a(int param_1,undefined1 *param_2,undefined4 param_3)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  
  uVar1 = (undefined1)((uint)param_3 >> 0x18);
  uVar2 = (undefined1)((uint)param_3 >> 0x10);
  uVar3 = (undefined1)((uint)param_3 >> 8);
  if (param_1 == 0) {
    *param_2 = (char)param_3;
    param_2[1] = uVar3;
    param_2[2] = uVar2;
    param_2[3] = uVar1;
  }
  else {
    *param_2 = uVar1;
    param_2[1] = uVar2;
    param_2[2] = uVar3;
    param_2[3] = (char)param_3;
  }
  return;
}


