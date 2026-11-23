/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifDrawFrame2 */

uchar Java_com_alensw_jni_JniUtils_gifDrawFrame2
                (void **arg0,void *arg1,int arg2,int arg3,int arg4,void *arg5,int arg6)

{
  int iVar1;
  int iVar2;
  
  if (arg2 == 0) {
    return '\0';
  }
  iVar1 = (**(code **)((int)*arg0 + 0x378))
                    (arg0,arg5,0,*(code **)((int)*arg0 + 0x378),arg0,arg1,arg2);
  if (arg4 == 0) {
    if (iVar1 == 0) goto LAB_00015520;
    iVar2 = 0;
  }
  else {
    if (iVar1 == 0) goto LAB_00015520;
    if ((arg3 < 0) || (*(int *)(arg2 + 0x31) <= arg3)) {
      iVar2 = 0;
    }
    else {
      iVar2 = __divsi3(*(undefined4 *)(arg2 + 0xc),arg6);
      iVar2 = FUN_00014760(arg2,arg3,arg4,iVar1,iVar2 << 2,arg6);
    }
  }
  (**(code **)((int)*arg0 + 0x37c))(arg0,arg5,iVar1,0);
  iVar1 = iVar2;
LAB_00015520:
  return (uchar)iVar1;
}


