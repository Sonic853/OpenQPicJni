/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fsDestroyScanner */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

void Java_com_alensw_jni_JniUtils_fsDestroyScanner(void **arg0,void *arg1,int arg2)

{
  void *pvVar1;
  void *pvVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  undefined4 *puVar6;
  bool bVar7;
  byte bVar8;
  
  bVar8 = 0;
  if (arg2 != 0) {
    puVar6 = (undefined4 *)(arg2 + 8);
    iVar4 = 0;
    do {
      pvVar2 = (void *)puVar6[iVar4];
      while (pvVar2 != (void *)0x0) {
        pvVar1 = *(void **)((int)pvVar2 + 8);
        operator_delete(pvVar2);
        pvVar2 = pvVar1;
      }
      iVar4 = iVar4 + 1;
    } while (iVar4 != 0x100);
    bVar7 = ((uint)puVar6 & 1) != 0;
    uVar5 = 0x400;
    if (bVar7) {
      uVar5 = 0x3ff;
      *(undefined1 *)(arg2 + 8) = 0;
      puVar6 = (undefined4 *)(arg2 + 9);
    }
    if (((uint)puVar6 & 2) != 0) {
      *(undefined2 *)puVar6 = 0;
      uVar5 = uVar5 - 2;
      puVar6 = (undefined4 *)((int)puVar6 + 2);
    }
    for (uVar3 = uVar5 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
      *puVar6 = 0;
      puVar6 = puVar6 + (uint)bVar8 * -2 + 1;
    }
    if ((uVar5 & 2) != 0) {
      *(undefined2 *)puVar6 = 0;
      puVar6 = (undefined4 *)((int)puVar6 + 2);
    }
    if (bVar7) {
      *(undefined1 *)puVar6 = 0;
    }
    operator_delete((void *)arg2);
  }
  return;
}


