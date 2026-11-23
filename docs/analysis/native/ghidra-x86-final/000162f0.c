/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fuGetAvailBytes */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

longlong Java_com_alensw_jni_JniUtils_fuGetAvailBytes(void **arg0,void *arg1,void *arg2)

{
  char *__file;
  undefined4 uVar1;
  int iVar2;
  statfs local_70;
  undefined4 uStack_14;
  
  uStack_14 = 0x162f9;
  __file = (char *)(**(code **)((int)*arg0 + 0x2a4))(arg0,arg2,0);
  iVar2 = 0;
  uVar1 = 0;
  if (__file != (char *)0x0) {
    iVar2 = statfs(__file,&local_70);
    if (iVar2 != 0) {
      local_70.f_bsize = 0;
      local_70.f_ffree = 0;
      local_70.f_fsid.__val[0] = 0;
    }
    (**(code **)((int)*arg0 + 0x2a8))(arg0,arg2,__file);
    uVar1 = (undefined4)((ulonglong)(uint)local_70.f_bsize * (ulonglong)local_70.f_ffree);
    iVar2 = (int)((ulonglong)(uint)local_70.f_bsize * (ulonglong)local_70.f_ffree >> 0x20) +
            local_70.f_fsid.__val[0] * local_70.f_bsize;
  }
  return CONCAT44(iVar2,uVar1);
}


