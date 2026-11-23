/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuSocketPair */

bool Java_com_alensw_jni_JniUtils_fuSocketPair
               (int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int *__fds;
  int iVar1;
  bool bVar2;
  
  __fds = (int *)(**(code **)(*param_1 + 0x2ec))
                           (param_1,param_3,0,*(code **)(*param_1 + 0x2ec),param_4);
  if (__fds == (int *)0x0) {
    bVar2 = false;
  }
  else {
    iVar1 = socketpair(1,1,0,__fds);
    bVar2 = iVar1 == 0;
    (**(code **)(*param_1 + 0x30c))(param_1,param_3,__fds,0);
  }
  return bVar2;
}


