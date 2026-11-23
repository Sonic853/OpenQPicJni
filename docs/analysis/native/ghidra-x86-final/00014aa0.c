/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fsCreateScanner */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

int Java_com_alensw_jni_JniUtils_fsCreateScanner(void **arg0,void *arg1,void *arg2)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  uint uVar3;
  uint uVar4;
  undefined4 *puVar5;
  bool bVar6;
  byte bVar7;
  
  bVar7 = 0;
  uVar4 = 0x400;
  uVar1 = (**(code **)((int)*arg0 + 0x1c))(arg0,arg2);
  puVar2 = operator_new(0x408);
  puVar5 = (undefined4 *)(puVar2 + 8);
  bVar6 = ((uint)puVar5 & 1) != 0;
  if (bVar6) {
    puVar5 = (undefined4 *)(puVar2 + 9);
    uVar4 = 0x3ff;
    puVar2[8] = 0;
  }
  if (((uint)puVar5 & 2) != 0) {
    *(undefined2 *)puVar5 = 0;
    uVar4 = uVar4 - 2;
    puVar5 = (undefined4 *)((int)puVar5 + 2);
  }
  for (uVar3 = uVar4 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
    *puVar5 = 0;
    puVar5 = puVar5 + (uint)bVar7 * -2 + 1;
  }
  if ((uVar4 & 2) != 0) {
    *(undefined2 *)puVar5 = 0;
    puVar5 = (undefined4 *)((int)puVar5 + 2);
  }
  if (bVar6) {
    *(undefined1 *)puVar5 = 0;
  }
  *puVar2 = 0;
  *(undefined4 *)(puVar2 + 4) = uVar1;
  return (int)puVar2;
}


