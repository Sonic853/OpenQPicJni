/* Ghidra pseudocode; not original source. GetFolderPath */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */
/* GetFolderPath(_JNIEnv*, _jobject*, StringT<char>&) */

int GetFolderPath(void **arg0,void *arg1,void *arg2)

{
  void *pvVar1;
  void *arg0_00;
  int iVar2;
  
  pvVar1 = _JNIEnv::CallObjectMethod(arg0,arg1,*(void **)PTR_g_mFileGetPath_0001af74);
  if (pvVar1 != (void *)0x0) {
    arg0_00 = (void *)(**(code **)((int)*arg0 + 0x2a4))(arg0,pvVar1,0);
    if (arg0_00 != (void *)0x0) {
      iVar2 = AddSlashToPath(arg0_00,arg2);
      (**(code **)((int)*arg0 + 0x2a8))(arg0,pvVar1,arg0_00);
      (**(code **)((int)*arg0 + 0x5c))(arg0,pvVar1);
      return iVar2;
    }
  }
  return 0;
}


