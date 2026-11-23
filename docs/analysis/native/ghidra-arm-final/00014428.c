/* Ghidra pseudocode; not original source. FUN_00014428 */

uint FUN_00014428(int param_1,int param_2)

{
  void *__buf;
  size_t __n;
  uint uVar1;
  uint uVar2;
  int iVar3;
  bool bVar4;
  
  __buf = malloc(0x2000);
  uVar2 = 0;
  if (__buf != (void *)0x0) {
    uVar2 = 0;
    iVar3 = 0;
    while (__n = read(param_1,__buf,0x2000), 0 < (int)__n) {
      uVar1 = write(param_2,__buf,__n);
      if (uVar1 != __n) {
        uVar2 = 0xffffffff;
        iVar3 = -1;
        break;
      }
      bVar4 = CARRY4(uVar2,uVar1);
      uVar2 = uVar2 + uVar1;
      iVar3 = iVar3 + ((int)uVar1 >> 0x1f) + (uint)bVar4;
    }
    free(__buf);
    uVar2 = ((iVar3 >> 0x1f) - iVar3) - (uint)((uint)(iVar3 >> 0x1f) < uVar2) >> 0x1f;
  }
  return uVar2;
}


