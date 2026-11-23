/* Ghidra pseudocode; not original source. FUN_000167b0 */

int FUN_000167b0(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int extraout_r2;
  undefined4 uVar5;
  undefined4 *puVar6;
  undefined8 uVar7;
  int aiStack_24 [3];
  undefined4 uStack_14;
  
  do {
    iVar1 = FUN_000166b0(param_1,*(undefined4 *)(param_2 + 0x40));
    if (iVar1 != 0) goto LAB_000167c2;
    *(undefined4 *)(param_1 + 0x14) = *(undefined4 *)(param_2 + 0x40);
    iVar2 = (**(code **)(param_1 + 0x10))(1,param_1,param_2);
  } while (iVar2 == 8);
  if (iVar2 == 7) {
    FUN_000167ae(0,*(undefined4 *)(param_2 + 0x40));
    uVar7 = restore_core_regs(param_2 + 4);
    iVar2 = DAT_000168a8;
    iVar3 = (int)uVar7;
    uStack_14 = 0x167eb;
    puVar6 = (undefined4 *)((int)aiStack_24 + DAT_000168a8);
    uVar5 = *(undefined4 *)(iVar3 + 0x18);
    *(undefined4 *)((int)&stack0xffffffec + DAT_000168a8) = *(undefined4 *)(iVar3 + 0xc);
    *(undefined4 *)(&stack0xfffffff0 + DAT_000168a8) = uVar5;
    aiStack_24[0] = param_2;
    aiStack_24[1] = param_1;
    aiStack_24[2] = iVar1;
    memcpy(&stack0xfffffff8 + DAT_000168a8,(void *)((int)((ulonglong)uVar7 >> 0x20) + 4),0x40);
    *(undefined4 *)(&stack0xfffffff4 + iVar2) = 0;
    *(undefined4 *)((int)aiStack_24 + iVar2 + 8) = 0;
    iVar1 = extraout_r2;
    while( true ) {
      iVar4 = FUN_000166b0(iVar3,*(undefined4 *)(&stack0x00000034 + iVar2));
      *(uint *)(&stack0xffffffe8 + iVar2) = 10 - (uint)(iVar1 == 0);
      if (iVar4 == 0) {
        *(undefined4 *)(iVar3 + 0x14) = *(undefined4 *)(&stack0x00000034 + iVar2);
        memcpy(&stack0x000001d4 + iVar2,&stack0xfffffff4 + iVar2,0x1e0);
        uVar5 = (**(code **)(iVar3 + 0x10))
                          (*(undefined4 *)(&stack0xffffffe8 + iVar2),iVar3,&stack0x000001d4 + iVar2)
        ;
        *(undefined4 *)(&stack0x00000038 + iVar2) = *(undefined4 *)(&stack0x0000020c + iVar2);
        *(undefined4 *)((int)aiStack_24 + iVar2 + 8) = uVar5;
      }
      else {
        *(uint *)(&stack0xffffffe8 + iVar2) = *(uint *)(&stack0xffffffe8 + iVar2) | 0x10;
        *(undefined4 *)(&stack0x00000038 + iVar2) = *(undefined4 *)(&stack0x0000002c + iVar2);
      }
      *(undefined4 *)((int)aiStack_24 + iVar2 + 4) = *(undefined4 *)(&stack0xfffffff0 + iVar2);
      *puVar6 = &stack0xfffffff4 + iVar2;
      iVar1 = (**(code **)((int)&stack0xffffffec + iVar2))
                        (1,*(undefined4 *)(&stack0xffffffe8 + iVar2),iVar3,iVar3);
      if (iVar1 != 0) {
        return 9;
      }
      if (iVar4 != 0) {
        return iVar4;
      }
      memcpy(&stack0xfffffff4 + iVar2,&stack0x000001d4 + iVar2,0x1e0);
      if (*(int *)((int)aiStack_24 + iVar2 + 8) != 8) break;
      iVar1 = 0;
    }
    if (*(int *)((int)aiStack_24 + iVar2 + 8) == 7) {
      FUN_000167ae(0,*(undefined4 *)(&stack0x00000034 + iVar2));
      restore_core_regs(&stack0xfffffff8 + iVar2);
    }
    return 9;
  }
LAB_000167c2:
                    /* WARNING: Subroutine does not return */
  abort();
}


