/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuCopyFile */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

undefined4
Java_com_alensw_jni_JniUtils_fuCopyFile
          (int *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char *__file;
  char *__file_00;
  int __fd;
  int __fd_00;
  undefined4 uVar1;
  
  __file = (char *)(**(code **)(*param_1 + 0x2a4))(param_1,param_3,0);
  __file_00 = (char *)(**(code **)(*param_1 + 0x2a4))(param_1,param_4,0);
  __fd = open(__file,0);
  __fd_00 = open(__file_00,0x41);
  (**(code **)(*param_1 + 0x2a8))(param_1,param_3,__file);
  (**(code **)(*param_1 + 0x2a8))(param_1,param_4,__file_00);
  if ((__fd_00 == -1) || (__fd == -1)) {
    uVar1 = 0;
    if (__fd_00 == -1) goto LAB_00016477;
  }
  else {
    uVar1 = FUN_00016060();
  }
  close(__fd_00);
LAB_00016477:
  if (__fd != -1) {
    close(__fd);
  }
  return uVar1;
}


