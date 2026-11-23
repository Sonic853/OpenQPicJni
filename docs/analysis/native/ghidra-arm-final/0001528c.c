/* Ghidra pseudocode; not original source. gifInit */

/* gifInit() */

int gifInit(void)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int *piVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  
  iVar2 = dlopen(DAT_000152dc + 0x15294,1);
  puVar6 = *(undefined4 **)(DAT_000152e0 + 0x152a2);
  puVar5 = *(undefined4 **)(DAT_000152e4 + 0x152a4);
  piVar4 = *(int **)(DAT_000152e8 + 0x152a6);
  if (iVar2 == 0) {
    *puVar6 = 0;
    *puVar5 = 0;
    *piVar4 = 0;
    iVar2 = 0;
  }
  else {
    uVar3 = dlsym(iVar2,DAT_000152ec + 0x152b4);
    iVar1 = DAT_000152f0;
    *puVar6 = uVar3;
    uVar3 = dlsym(iVar2,iVar1 + 0x152c0);
    iVar1 = DAT_000152f4;
    *puVar5 = uVar3;
    iVar2 = dlsym(iVar2,iVar1 + 0x152cc);
    *piVar4 = iVar2;
  }
  return iVar2;
}


