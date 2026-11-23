/* Ghidra pseudocode; not original source. __gnu_Unwind_Resume */

void __gnu_Unwind_Resume(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 0xc);
  *(undefined4 *)(param_2 + 0x40) = *(undefined4 *)(param_1 + 0x14);
  if (iVar1 == 0) {
    iVar1 = (**(code **)(param_1 + 0x10))(2,param_1,param_2);
    if (iVar1 != 7) {
      if (iVar1 != 8) goto LAB_00016952;
      FUN_000167b0(param_1,param_2);
    }
    FUN_000167ae(0,*(undefined4 *)(param_2 + 0x40));
    restore_core_regs(param_2 + 4);
  }
  else {
    FUN_000167ea(param_1,param_2,1);
  }
LAB_00016952:
                    /* WARNING: Subroutine does not return */
  abort();
}


