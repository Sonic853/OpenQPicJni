/* Ghidra pseudocode; not original source. FUN_00016060 */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

uint __regparm3 FUN_00016060(int param_1,int param_2)

{
  void *__buf;
  uint uVar1;
  uint __n;
  uint uVar2;
  int iVar3;
  bool bVar4;
  
  __buf = malloc(0x2000);
  if (__buf == (void *)0x0) {
    return 0;
  }
  uVar2 = 0;
  iVar3 = 0;
  do {
    __n = read(param_1,__buf,0x2000);
    if ((int)__n < 1) {
      uVar2 = ((iVar3 >> 0x1f) - iVar3) - (uint)((uint)(iVar3 >> 0x1f) < uVar2) >> 0x1f;
LAB_00016101:
      free(__buf);
      return uVar2;
    }
    uVar1 = write(param_2,__buf,__n);
    if (__n != uVar1) {
      uVar2 = 0;
      goto LAB_00016101;
    }
    bVar4 = CARRY4(uVar2,__n);
    uVar2 = uVar2 + __n;
    iVar3 = iVar3 + ((int)__n >> 0x1f) + (uint)bVar4;
  } while( true );
}


