/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuGetFileTime */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

int Java_com_alensw_jni_JniUtils_fuGetFileTime(void **arg0,void *arg1,void *arg2)

{
  char *__file;
  int iVar1;
  stat local_7c;
  undefined4 uStack_14;
  
  uStack_14 = 0x16269;
  __file = (char *)(**(code **)((int)*arg0 + 0x2a4))(arg0,arg2,0);
  iVar1 = 0;
  if (__file != (char *)0x0) {
    iVar1 = stat(__file,&local_7c);
    if (iVar1 != 0) {
      local_7c.st_ctim.tv_sec = 0;
    }
    (**(code **)((int)*arg0 + 0x2a8))(arg0,arg2,__file);
    iVar1 = local_7c.st_ctim.tv_sec;
  }
  return iVar1;
}


