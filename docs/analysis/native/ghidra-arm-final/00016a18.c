/* Ghidra pseudocode; not original source. __gnu_Unwind_Backtrace */

int __gnu_Unwind_Backtrace(code *param_1,undefined4 param_2,int param_3)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  undefined1 *puVar4;
  undefined1 *puVar5;
  undefined1 *puVar6;
  
  iVar2 = DAT_00016a84;
  puVar4 = &stack0xffffffec + DAT_00016a84;
  puVar5 = &stack0xffffffec + DAT_00016a84;
  puVar6 = &stack0xffffffec + DAT_00016a84;
  *(undefined4 *)(param_3 + 0x40) = *(undefined4 *)(param_3 + 0x3c);
  memcpy(&stack0x00000048 + iVar2,(void *)(param_3 + 4),0x40);
  *(undefined4 *)(&stack0x00000044 + iVar2) = 0xffffffff;
  do {
    puVar1 = &stack0x00000044 + iVar2;
    iVar3 = FUN_000166b0(puVar4,*(undefined4 *)(&stack0x00000084 + iVar2));
    if (iVar3 != 0) break;
    FUN_00016a00(puVar1,0xc,puVar5);
    iVar3 = (*param_1)(puVar1,param_2);
    if (iVar3 != 0) break;
    iVar3 = (**(code **)(&stack0xfffffffc + iVar2))(8,puVar6,puVar1);
    if (iVar3 == 5) goto LAB_00016a72;
  } while (iVar3 != 9);
  iVar3 = 9;
LAB_00016a72:
  FUN_00016750(puVar1);
  return iVar3;
}


