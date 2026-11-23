/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_init */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

int Java_com_alensw_jni_JniUtils_init(void **arg0,void *arg1,void *arg2)

{
  undefined *puVar1;
  undefined4 uVar2;
  char *__src;
  int iVar3;
  size_t sVar4;
  size_t __n;
  size_t local_20;
  
  uVar2 = (**(code **)((int)*arg0 + 0x18))(arg0,"java/lang/Integer");
  uVar2 = (**(code **)((int)*arg0 + 0x54))(arg0,uVar2);
  *(undefined4 *)PTR_g_cInteger_0001af64 = uVar2;
  uVar2 = (**(code **)((int)*arg0 + 0x84))(arg0,uVar2,"<init>",&DAT_00018e62);
  *(undefined4 *)PTR_g_mIntegerInit_0001af68 = uVar2;
  uVar2 = (**(code **)((int)*arg0 + 0x18))(arg0,"java/lang/Double");
  uVar2 = (**(code **)((int)*arg0 + 0x54))(arg0,uVar2);
  *(undefined4 *)PTR_g_cDouble_0001af6c = uVar2;
  uVar2 = (**(code **)((int)*arg0 + 0x84))(arg0,uVar2,"<init>",&DAT_00018e7f);
  *(undefined4 *)PTR_g_mDoubleInit_0001af70 = uVar2;
  uVar2 = (**(code **)((int)*arg0 + 0x18))(arg0,"java/io/File");
  uVar2 = (**(code **)((int)*arg0 + 0x84))(arg0,uVar2,"getPath","()Ljava/lang/String;");
  *(undefined4 *)PTR_g_mFileGetPath_0001af74 = uVar2;
  __src = (char *)(**(code **)((int)*arg0 + 0x2a4))(arg0,arg2,0);
  if (__src == (char *)0x0) goto LAB_000186c9;
  if (*__src == '\0') {
    local_20 = 0xffffffff;
    __n = 0;
LAB_000186e3:
    memcpy(PTR_g_szSDPath_0001af54,__src,__n);
    puVar1 = PTR_g_szSDPath_0001af54;
    sVar4 = __n;
    if (__src[local_20] != '/') {
      sVar4 = __n + 1;
      PTR_g_szSDPath_0001af54[__n] = 0x2f;
      puVar1[__n + 1] = 0;
    }
    *(size_t *)PTR_g_cchSDPath_0001af50 = sVar4;
  }
  else {
    __n = 0;
    do {
      local_20 = __n;
      __n = local_20 + 1;
    } while (__src[__n] != '\0');
    if ((int)__n < 0x3fc) goto LAB_000186e3;
  }
  (**(code **)((int)*arg0 + 0x2a8))(arg0,arg2,__src);
LAB_000186c9:
  iVar3 = gifInit();
  return iVar3;
}


