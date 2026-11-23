/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuHasNoMedia */

uchar Java_com_alensw_jni_JniUtils_fuHasNoMedia(void **arg0,void *arg1,void *arg2)

{
  uchar uVar1;
  int iVar2;
  
  iVar2 = (**(code **)((int)*arg0 + 0x2a4))(arg0,arg2,0);
  uVar1 = '\0';
  if (iVar2 != 0) {
    uVar1 = FUN_00015ee0();
    (**(code **)((int)*arg0 + 0x2a8))(arg0,arg2,iVar2);
  }
  return uVar1;
}


