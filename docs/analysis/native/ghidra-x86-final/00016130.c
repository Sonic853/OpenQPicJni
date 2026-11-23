/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuSocketPair */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

bool Java_com_alensw_jni_JniUtils_fuSocketPair(int *param_1,undefined4 param_2,undefined4 param_3)

{
  int *__fds;
  int iVar1;
  bool bVar2;
  
  __fds = (int *)(**(code **)(*param_1 + 0x2ec))(param_1,param_3,0);
  bVar2 = false;
  if (__fds != (int *)0x0) {
    iVar1 = socketpair(1,1,0,__fds);
    (**(code **)(*param_1 + 0x30c))(param_1,param_3,__fds,0);
    bVar2 = iVar1 == 0;
  }
  return bVar2;
}


