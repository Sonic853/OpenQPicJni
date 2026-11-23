/* Ghidra pseudocode; not original source. FUN_00012b70 */

undefined2 FUN_00012b70(int param_1,undefined2 *param_2)

{
  undefined2 uVar1;
  
  uVar1 = *param_2;
  if (param_1 != 0) {
    uVar1 = CONCAT11(*(undefined1 *)param_2,*(undefined1 *)((int)param_2 + 1));
  }
  return uVar1;
}


