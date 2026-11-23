/* Ghidra pseudocode; not original source. FUN_00015ee0 */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

undefined4 __regparm3 FUN_00015ee0(char *param_1)

{
  char *__dest;
  char cVar1;
  int iVar2;
  char *pcVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  char *pcVar7;
  stat local_484;
  char local_425 [9];
  char acStack_41c [1020];
  int local_20;
  undefined4 uStack_14;
  
  uStack_14 = 0x15ee9;
  local_20 = *(int *)PTR___stack_chk_guard_0001af4c;
  if ((param_1 != (char *)0x0) && (*param_1 != '\0')) {
    iVar5 = 0;
    do {
      iVar6 = iVar5;
      iVar5 = iVar6 + 1;
    } while (param_1[iVar6 + 1] != '\0');
    if (iVar5 < 0x404) {
      __dest = local_425 + 1;
      strcpy(__dest,param_1);
      iVar2 = stat(__dest,&local_484);
      if ((iVar2 == 0) && ((local_484.st_mode & 0xf000) == 0x4000)) {
        if (local_425[iVar6 + 1] != '/') {
          local_425[iVar6 + 2] = '/';
          iVar5 = iVar6 + 2;
        }
        builtin_strncpy(local_425 + iVar5 + 1,".nomedia",8);
        acStack_41c[iVar5] = '\0';
        iVar6 = access(__dest,0);
        if (iVar6 == 0) {
LAB_00016044:
          uVar4 = 1;
          goto LAB_00015f8e;
        }
        local_425[iVar5] = '\0';
        iVar5 = iVar5 + -1;
      }
      pcVar3 = __dest + iVar5;
      if (__dest < pcVar3) {
        while (pcVar7 = pcVar3 + -1, __dest <= pcVar7) {
          cVar1 = pcVar3[-1];
          while (cVar1 != '/') {
            pcVar7 = pcVar7 + -1;
            if (pcVar7 == local_425) goto LAB_00015f8c;
            cVar1 = *pcVar7;
          }
          if (pcVar3 == pcVar7) break;
          builtin_strncpy(pcVar7 + 1,".nomedia",9);
          iVar5 = access(__dest,0);
          if (iVar5 == 0) goto LAB_00016044;
          pcVar3 = pcVar7 + -1;
          if (pcVar3 <= __dest) break;
        }
      }
    }
  }
LAB_00015f8c:
  uVar4 = 0;
LAB_00015f8e:
  if (local_20 == *(int *)PTR___stack_chk_guard_0001af4c) {
    return uVar4;
  }
                    /* WARNING: Subroutine does not return */
  FUN_00011750();
}


