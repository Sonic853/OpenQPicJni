/* Ghidra pseudocode; not original source. FUN_000167ea */

int FUN_000167ea(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  undefined4 *puVar5;
  
  iVar1 = DAT_000168a8;
  puVar5 = (undefined4 *)(&stack0xffffffec + DAT_000168a8);
  uVar4 = *(undefined4 *)(param_1 + 0x18);
  *(undefined4 *)(&stack0xfffffffc + DAT_000168a8) = *(undefined4 *)(param_1 + 0xc);
  *(undefined4 *)(&stack0x00000000 + DAT_000168a8) = uVar4;
  memcpy(&stack0x00000008 + DAT_000168a8,(void *)(param_2 + 4),0x40);
  *(undefined4 *)(&stack0x00000004 + iVar1) = 0;
  *(undefined4 *)(&stack0xfffffff4 + iVar1) = 0;
  while( true ) {
    iVar2 = FUN_000166b0(param_1,*(undefined4 *)(&stack0x00000044 + iVar1));
    *(uint *)(&stack0xfffffff8 + iVar1) = 10 - (uint)(param_3 == 0);
    if (iVar2 == 0) {
      *(undefined4 *)(param_1 + 0x14) = *(undefined4 *)(&stack0x00000044 + iVar1);
      memcpy(&stack0x000001e4 + iVar1,&stack0x00000004 + iVar1,0x1e0);
      uVar4 = (**(code **)(param_1 + 0x10))
                        (*(undefined4 *)(&stack0xfffffff8 + iVar1),param_1,&stack0x000001e4 + iVar1)
      ;
      *(undefined4 *)(&stack0x00000048 + iVar1) = *(undefined4 *)(&stack0x0000021c + iVar1);
      *(undefined4 *)(&stack0xfffffff4 + iVar1) = uVar4;
    }
    else {
      *(uint *)(&stack0xfffffff8 + iVar1) = *(uint *)(&stack0xfffffff8 + iVar1) | 0x10;
      *(undefined4 *)(&stack0x00000048 + iVar1) = *(undefined4 *)(&stack0x0000003c + iVar1);
    }
    *(undefined4 *)(&stack0xfffffff0 + iVar1) = *(undefined4 *)(&stack0x00000000 + iVar1);
    *puVar5 = &stack0x00000004 + iVar1;
    iVar3 = (**(code **)(&stack0xfffffffc + iVar1))
                      (1,*(undefined4 *)(&stack0xfffffff8 + iVar1),param_1,param_1);
    if (iVar3 != 0) {
      return 9;
    }
    if (iVar2 != 0) {
      return iVar2;
    }
    memcpy(&stack0x00000004 + iVar1,&stack0x000001e4 + iVar1,0x1e0);
    if (*(int *)(&stack0xfffffff4 + iVar1) != 8) break;
    param_3 = 0;
  }
  if (*(int *)(&stack0xfffffff4 + iVar1) == 7) {
    FUN_000167ae(0,*(undefined4 *)(&stack0x00000044 + iVar1));
    restore_core_regs(&stack0x00000008 + iVar1);
  }
  return 9;
}


