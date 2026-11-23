/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuGetFileSize */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

longlong Java_com_alensw_jni_JniUtils_fuGetFileSize(void **arg0,void *arg1,void *arg2)

{
  char *__file;
  int iVar1;
  __off_t _Var2;
  __blksize_t _Var3;
  stat local_7c;
  undefined4 uStack_14;
  
  uStack_14 = 0x161c9;
  __file = (char *)(**(code **)((int)*arg0 + 0x2a4))(arg0,arg2,0);
  _Var2 = 0;
  _Var3 = 0;
  if (__file != (char *)0x0) {
    iVar1 = stat(__file,&local_7c);
    if (iVar1 != 0) {
      local_7c.st_size = 0;
      local_7c.st_blksize = 0;
    }
    (**(code **)((int)*arg0 + 0x2a8))(arg0,arg2,__file);
    _Var2 = local_7c.st_size;
    _Var3 = local_7c.st_blksize;
  }
  return CONCAT44(_Var3,_Var2);
}


