/* Ghidra pseudocode; not original source. FUN_00012e98 */

undefined8 FUN_00012e98(void *param_1,undefined2 *param_2,int param_3,uint param_4,uint param_5)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  uVar1 = FUN_00012b70(*(undefined1 *)((int)param_1 + 4),param_3);
  *param_2 = uVar1;
  iVar2 = FUN_00012b70(*(undefined1 *)((int)param_1 + 4),param_3 + 2);
  param_2[1] = (short)iVar2;
  iVar3 = ExifParser::Get32U(param_1,(void *)(param_3 + 4));
  *(int *)(param_2 + 2) = iVar3;
  uVar4 = 0;
  if (iVar2 - 1U < 0xc) {
    uVar5 = iVar3 * (uint)*(ushort *)(iVar2 * 2 + DAT_00012f04 + 0x12ed6);
    *(uint *)(param_2 + 4) = uVar5;
    if (uVar5 < 5) {
      *(void **)(param_2 + 6) = (void *)(param_3 + 8);
    }
    else {
      iVar2 = ExifParser::Get32U(param_1,(void *)(param_3 + 8));
      *(uint *)(param_2 + 6) = param_4 + iVar2;
    }
    uVar4 = 0;
    if (param_4 < *(uint *)(param_2 + 6)) {
      uVar4 = (uint)(*(uint *)(param_2 + 6) + uVar5 <= param_5);
    }
  }
  return CONCAT44(param_1,uVar4);
}


