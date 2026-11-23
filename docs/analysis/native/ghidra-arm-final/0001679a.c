/* Ghidra pseudocode; not original source. FUN_0001679a */

undefined4 FUN_0001679a(int *param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if (*param_1 != 0) {
    uVar1 = *(undefined4 *)(*param_1 + (int)param_1);
  }
  return uVar1;
}


