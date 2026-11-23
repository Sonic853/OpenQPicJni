/* Ghidra pseudocode; not original source. FUN_0001667e */

undefined4 FUN_0001667e(int param_1)

{
  undefined4 *puVar1;
  
  if (param_1 == 1) {
    puVar1 = (undefined4 *)(DAT_000166a8 + 0x16698);
  }
  else if (param_1 == 2) {
    puVar1 = (undefined4 *)(DAT_000166ac + 0x1669e);
  }
  else {
    if (param_1 != 0) {
      return 0;
    }
    puVar1 = (undefined4 *)(DAT_000166a4 + 0x16692);
  }
  return *puVar1;
}


