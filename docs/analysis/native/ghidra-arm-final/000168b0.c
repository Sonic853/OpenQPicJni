/* Ghidra pseudocode; not original source. __gnu_Unwind_RaiseException */

undefined4 __gnu_Unwind_RaiseException(int param_1,int param_2)

{
  int iVar1;
  undefined4 local_1f8;
  undefined1 auStack_1f4 [60];
  undefined4 local_1b8;
  
  *(undefined4 *)(param_2 + 0x40) = *(undefined4 *)(param_2 + 0x3c);
  memcpy(auStack_1f4,(void *)(param_2 + 4),0x40);
  local_1f8 = 0xffffffff;
  do {
    iVar1 = FUN_000166b0(param_1,local_1b8);
    if (iVar1 != 0) {
      return 9;
    }
    iVar1 = (**(code **)(param_1 + 0x10))(0,param_1,&local_1f8);
  } while (iVar1 == 8);
  FUN_00016750(&local_1f8);
  if (iVar1 == 6) {
    FUN_000167b0(param_1,param_2);
  }
  return 9;
}


