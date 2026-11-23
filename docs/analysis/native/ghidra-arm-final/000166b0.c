/* Ghidra pseudocode; not original source. FUN_000166b0 */

undefined8 FUN_000166b0(int param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  int local_14;
  
  if (*(int *)(DAT_00016744 + 0x166b8) == 0) {
    iVar1 = *(int *)(DAT_0001674c + 0x166dc);
    local_14 = *(int *)(DAT_00016748 + 0x166da) - iVar1 >> 3;
LAB_000166e6:
    iVar1 = FUN_0001660c(iVar1,local_14,param_2 + -2);
    if (iVar1 != 0) {
      uVar2 = FUN_000165f4();
      iVar3 = *(int *)(iVar1 + 4);
      *(undefined4 *)(param_1 + 0x48) = uVar2;
      if (iVar3 == 1) {
        *(undefined4 *)(param_1 + 0x10) = 0;
        uVar2 = 5;
        goto LAB_00016742;
      }
      if (-1 < iVar3) {
        uVar2 = FUN_000165f4();
        *(undefined4 *)(param_1 + 0x4c) = uVar2;
      }
      else {
        *(int *)(param_1 + 0x4c) = iVar1 + 4;
      }
      *(uint *)(param_1 + 0x50) = (uint)(-1 >= iVar3);
      if ((int)**(uint **)(param_1 + 0x4c) < 0) {
        iVar1 = FUN_0001667e((**(uint **)(param_1 + 0x4c) & 0xfffffff) >> 0x18);
        *(int *)(param_1 + 0x10) = iVar1;
        if (iVar1 == 0) goto LAB_00016736;
      }
      else {
        uVar2 = FUN_000165f4();
        *(undefined4 *)(param_1 + 0x10) = uVar2;
      }
      uVar2 = 0;
      goto LAB_00016742;
    }
    *(undefined4 *)(param_1 + 0x10) = 0;
  }
  else {
    local_14 = param_2;
    iVar1 = __gnu_Unwind_Find_exidx(param_2 + -2,&local_14);
    if (iVar1 != 0) goto LAB_000166e6;
    *(undefined4 *)(param_1 + 0x10) = 0;
  }
LAB_00016736:
  uVar2 = 9;
LAB_00016742:
  return CONCAT44(param_1,uVar2);
}


