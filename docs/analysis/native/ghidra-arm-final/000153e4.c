/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifDrawFrame */

uchar Java_com_alensw_jni_JniUtils_gifDrawFrame
                (void **arg0,void *arg1,int arg2,int arg3,int arg4,void *arg5)

{
  int iVar1;
  uchar uVar2;
  int iVar3;
  undefined4 uVar4;
  int local_30;
  undefined4 local_2c [2];
  undefined4 local_24;
  int local_20;
  
  if (arg2 == 0) {
    return '\0';
  }
  if (arg5 == (void *)0x0) {
    return '\0';
  }
  if (((((code *)**(undefined4 **)(DAT_000154ac + 0x153fe) == (code *)0x0) ||
       (local_30 = (*(code *)**(undefined4 **)(DAT_000154ac + 0x153fe))(arg0,arg5,local_2c),
       local_30 != 0)) || (local_20 != 1)) ||
     (((code *)**(undefined4 **)(DAT_000154b0 + 0x15428) == (code *)0x0 ||
      (iVar3 = (*(code *)**(undefined4 **)(DAT_000154b0 + 0x15428))(arg0,arg5,&local_30),
      iVar1 = local_30, iVar3 != 0)))) {
    return '\0';
  }
  if (arg4 != 0) {
    uVar2 = '\0';
    if (local_30 == 0) goto LAB_00015472;
    if ((-1 < arg3) && (arg3 < *(int *)(arg2 + 0x31))) {
      uVar4 = __udivsi3(*(undefined4 *)(arg2 + 0xc),local_2c[0],*(int *)(arg2 + 0x31),local_24,
                        local_24);
      uVar2 = FUN_00014760(arg2,arg3,arg4,iVar1,local_24,uVar4);
      goto LAB_00015472;
    }
  }
  uVar2 = '\0';
LAB_00015472:
  if (((code *)**(undefined4 **)(DAT_000154b4 + 0x15478) != (code *)0x0) && (local_30 != 0)) {
    (*(code *)**(undefined4 **)(DAT_000154b4 + 0x15478))(arg0,arg5);
  }
  return uVar2;
}


