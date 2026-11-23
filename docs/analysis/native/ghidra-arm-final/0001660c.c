/* Ghidra pseudocode; not original source. FUN_0001660c */

int FUN_0001660c(int param_1,int param_2,uint param_3)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int local_2c;
  int local_28;
  
  if (param_2 == 0) {
    return 0;
  }
  local_2c = 0;
  local_28 = param_2 + -1;
LAB_00016622:
  do {
    iVar3 = (local_2c + local_28) / 2;
    iVar4 = param_1 + iVar3 * 8;
    uVar1 = FUN_000165f4(iVar4);
    if (iVar3 == param_2 + -1) {
      if (uVar1 <= param_3) {
        return iVar4;
      }
    }
    else {
      iVar2 = FUN_000165f4(param_1 + iVar3 * 8 + 8);
      if (uVar1 <= param_3) {
        if (param_3 <= iVar2 - 1U) {
          return iVar4;
        }
        local_2c = iVar3 + 1;
        goto LAB_00016622;
      }
    }
    if (iVar3 == local_2c) {
      return 0;
    }
    local_28 = iVar3 + -1;
  } while( true );
}


