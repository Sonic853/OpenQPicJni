/* Ghidra pseudocode; not original source. FUN_00012b3c */

int FUN_00012b3c(byte *param_1,int param_2,byte *param_3,int param_4)

{
  int iVar1;
  byte *pbVar2;
  byte *pbVar3;
  
  pbVar2 = param_1 + param_2;
  pbVar3 = param_3 + param_4;
  while( true ) {
    if ((pbVar2 <= param_1) || (pbVar3 <= param_3)) {
      return 0;
    }
    iVar1 = (uint)*param_1 - (uint)*param_3;
    if (iVar1 != 0) {
      return iVar1;
    }
    if (*param_3 == 0) break;
    param_1 = param_1 + 1;
    param_3 = param_3 + 1;
  }
  return 0;
}


