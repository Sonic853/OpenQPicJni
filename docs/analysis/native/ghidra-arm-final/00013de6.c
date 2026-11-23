/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fsCreateScanner */

int Java_com_alensw_jni_JniUtils_fsCreateScanner(void **arg0,void *arg1,void *arg2)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  
  uVar1 = (**(code **)((int)*arg0 + 0x1c))(arg0,arg2);
  puVar2 = operator_new(0x408);
  memset(puVar2 + 8,0,0x400);
  *(undefined4 *)(puVar2 + 4) = uVar1;
  *puVar2 = 0;
  return (int)puVar2;
}


