/* Ghidra pseudocode; not original source. AddToFolder */

/* FileScanner::AddToFolder(_JNIEnv*, _jobject*, char const*, char, stat const&) */

uchar FileScanner::AddToFolder(void *arg0,void **arg1,void *arg2,void *arg3,uchar arg4,void *arg5)

{
  int iVar1;
  int iVar2;
  uchar uVar3;
  
  iVar1 = (**(code **)((int)*arg1 + 0x29c))(arg1,arg3);
  uVar3 = '\0';
  if (iVar1 != 0) {
    uVar3 = '\x01';
    _JNIEnv::CallVoidMethod
              (arg1,arg2,*(void **)((int)arg0 + 4),(uint)arg4,*(undefined4 *)((int)arg5 + 0x50));
    iVar2 = (**(code **)((int)*arg1 + 0x390))(arg1);
    if (iVar2 != 0) {
      uVar3 = '\0';
      (**(code **)((int)*arg1 + 0x44))(arg1);
    }
  }
  (**(code **)((int)*arg1 + 0x5c))(arg1,iVar1);
  return uVar3;
}


