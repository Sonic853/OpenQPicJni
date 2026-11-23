/* Ghidra pseudocode; not original source. GrowFile */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */
/* ExifParser::GrowFile(int, unsigned int, int) */

uchar ExifParser::GrowFile(int arg0,int arg1,int arg2)

{
  uint __offset;
  size_t __n;
  size_t sVar1;
  __off_t _Var2;
  bool bVar3;
  undefined1 local_1020 [4096];
  int local_20;
  undefined4 uStack_14;
  
  uStack_14 = 0x13759;
  local_20 = *(int *)PTR___stack_chk_guard_0001af4c;
  if (arg0 != -1) {
    __offset = lseek(arg0,0,2);
    if (((__offset != 0xffffffff) && ((uint)arg1 <= __offset)) && (-1 < arg2)) {
      bVar3 = true;
      if (arg2 != 0) {
        if ((uint)arg1 < __offset) {
          do {
            sVar1 = 0x1000;
            if (__offset - arg1 < 0x1001) {
              sVar1 = __offset - arg1;
            }
            __offset = __offset - sVar1;
            _Var2 = lseek(arg0,__offset,0);
            if (_Var2 == -1) goto LAB_00013880;
            __n = read(arg0,local_1020,sVar1);
            if (__n != sVar1) goto LAB_00013880;
            _Var2 = lseek(arg0,arg2 + __offset,0);
            if (_Var2 == -1) goto LAB_00013880;
            sVar1 = write(arg0,local_1020,__n);
            if (__n != sVar1) goto LAB_00013880;
          } while ((uint)arg1 < __offset);
        }
        _Var2 = lseek(arg0,arg1,0);
        bVar3 = _Var2 == arg1;
      }
      goto LAB_00013882;
    }
  }
LAB_00013880:
  bVar3 = false;
LAB_00013882:
  if (local_20 == *(int *)PTR___stack_chk_guard_0001af4c) {
    return bVar3;
  }
                    /* WARNING: Subroutine does not return */
  FUN_00011750();
}


