/* Ghidra pseudocode; not original source. FUN_0001448c */

void FUN_0001448c(char *param_1)

{
  stat *__buf;
  char cVar1;
  char *__dest;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  char *pcVar5;
  int iVar6;
  char *pcVar7;
  char *pcVar8;
  int *piVar9;
  
  iVar2 = DAT_00014570;
  piVar9 = *(int **)(DAT_0001456c + 0x14498);
  *(int *)(&stack0x00000460 + DAT_00014570) = *piVar9;
  pcVar5 = param_1;
  if (param_1 != (char *)0x0) {
    do {
      iVar6 = (int)pcVar5 - (int)param_1;
      cVar1 = *pcVar5;
      pcVar5 = pcVar5 + 1;
    } while (cVar1 != '\0');
    *(int *)(&stack0xfffffff0 + DAT_00014570) = iVar6;
    if ((iVar6 != 0) && (iVar6 <= DAT_00014574)) {
      pcVar5 = &stack0x0000005c + DAT_00014570;
      __buf = (stat *)(&stack0xfffffff4 + DAT_00014570);
      strcpy(pcVar5,param_1);
      iVar4 = stat(pcVar5,__buf);
      if ((iVar4 == 0) && ((*(uint *)(&stack0x00000004 + iVar2) & 0xf000) == 0x4000)) {
        if (pcVar5[iVar6 + -1] != '/') {
          iVar6 = iVar6 + 1;
          pcVar5[*(int *)(&stack0xfffffff0 + iVar2)] = '/';
        }
        strcpy(pcVar5 + iVar6,(char *)(DAT_00014578 + 0x14504));
        iVar4 = access(pcVar5,0);
        if (iVar4 == 0) {
LAB_0001454c:
          uVar3 = 1;
          goto LAB_00014554;
        }
        iVar6 = iVar6 + -1;
        pcVar5[iVar6] = '\0';
      }
      pcVar7 = pcVar5 + iVar6;
      while (pcVar5 < pcVar7) {
        pcVar8 = pcVar7;
        do {
          __dest = pcVar8;
          pcVar8 = __dest + -1;
          if (pcVar8 == &stack0x0000005b + iVar2) goto LAB_000144ba;
        } while (*pcVar8 != '/');
        if (pcVar8 == pcVar7) break;
        strcpy(__dest,(char *)(DAT_0001457c + 0x1453e));
        iVar6 = access(pcVar5,0);
        if (iVar6 == 0) goto LAB_0001454c;
        pcVar7 = __dest + -2;
      }
    }
  }
LAB_000144ba:
  uVar3 = 0;
LAB_00014554:
  if (*(int *)(&stack0x00000460 + iVar2) == *piVar9) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail(uVar3);
}


