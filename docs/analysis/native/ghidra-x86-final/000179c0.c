/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifDecodeFrame */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

int Java_com_alensw_jni_JniUtils_gifDecodeFrame(void **arg0,void *arg1,int arg2,int arg3,int arg4)

{
  int arg2_00;
  void *__s;
  int iVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  
  if (arg2 == 0) {
    return 0;
  }
  if (arg3 < 0) {
    return 0;
  }
  if (*(int *)(arg2 + 0x31) <= arg3) {
    return 0;
  }
  iVar5 = arg3 * 0x28 + *(int *)(arg2 + 0x35);
  if (iVar5 == 0) {
    return 0;
  }
  if (arg4 == 0) {
    return 0;
  }
  __s = *(void **)(arg2 + 0x25);
  iVar4 = iVar5;
  if (__s == (void *)0x0) {
    __s = operator_new(0x4048);
    memset(__s,0,0x4048);
    *(void **)(arg2 + 0x25) = __s;
    if (__s == (void *)0x0) goto LAB_00017a8a;
    iVar4 = *(int *)(arg2 + 0x35) + arg3 * 0x28;
  }
  iVar1 = (uint)*(ushort *)(iVar4 + 4) * (uint)*(ushort *)(iVar4 + 6);
  arg2_00 = *(int *)(arg2 + 0xc) * *(int *)(arg2 + 0x10);
  if (iVar1 - arg2_00 == 0 || iVar1 < arg2_00) {
    arg2_00 = iVar1;
  }
  iVar1 = ff_lzw_decode_init(__s,*(void **)(iVar4 + 0x20),*(int *)(iVar4 + 0x24),0);
  iVar2 = 0;
  bVar3 = 1;
  if (iVar1 == 0) {
    iVar2 = ff_lzw_decode(__s,(void *)arg4,arg2_00);
    bVar3 = (byte)~(byte)((uint)iVar2 >> 0x18) >> 7;
    if (arg2_00 <= iVar2) goto LAB_00017a8a;
  }
  else if (arg2_00 < 1) goto LAB_00017a8a;
  if ((bVar3 != 0) && (*(int *)(iVar4 + 0x10) != -1)) {
    memset((void *)(iVar2 + arg4),*(int *)(iVar4 + 0x10),arg2_00 - iVar2);
  }
LAB_00017a8a:
  return *(int *)(iVar5 + 8);
}


