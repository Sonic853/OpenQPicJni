/* Ghidra pseudocode; not original source. __gnu_Unwind_Resume_or_Rethrow */

void __gnu_Unwind_Resume_or_Rethrow(int param_1,int param_2,undefined4 param_3,undefined4 param_4)

{
  if (*(int *)(param_1 + 0xc) == 0) {
    __gnu_Unwind_RaiseException();
  }
  else {
    *(undefined4 *)(param_2 + 0x40) = *(undefined4 *)(param_2 + 0x3c);
    FUN_000167ea(param_1,param_2,0,*(undefined4 *)(param_2 + 0x3c),param_4);
  }
  return;
}


