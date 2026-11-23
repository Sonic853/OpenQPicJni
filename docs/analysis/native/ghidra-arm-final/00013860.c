/* Ghidra pseudocode; not original source. GrowFile */

/* ExifParser::GrowFile(int, unsigned int, int) */

uchar ExifParser::GrowFile(int arg0,int arg1,int arg2)

{
  int iVar1;
  uint __offset;
  __off_t _Var2;
  size_t sVar3;
  undefined4 *puVar4;
  uint __nbytes;
  bool bVar5;
  
  iVar1 = DAT_00013920;
  puVar4 = *(undefined4 **)(DAT_0001391c + 0x13868);
  *(int *)(&stack0xfffffff0 + DAT_00013920) = arg2;
  *(undefined4 *)(&stack0xffffffec + DAT_00013924 + DAT_00013920) = *puVar4;
  *(undefined4 **)(&stack0xfffffff8 + DAT_00013920) = puVar4;
  if ((((arg0 != -1) && (__offset = lseek(arg0,0,2), __offset != 0xffffffff)) &&
      ((uint)arg1 <= __offset)) && (-1 < *(int *)(&stack0xfffffff0 + iVar1))) {
    bVar5 = true;
    if (*(int *)(&stack0xfffffff0 + iVar1) == 0) goto LAB_00013902;
    while( true ) {
      if (__offset <= (uint)arg1) {
        _Var2 = lseek(arg0,arg1,0);
        bVar5 = _Var2 == arg1;
        goto LAB_00013902;
      }
      __nbytes = __offset - arg1;
      if (0x1000 < __offset - arg1) {
        __nbytes = 0x1000;
      }
      __offset = __offset - __nbytes;
      _Var2 = lseek(arg0,__offset,0);
      if (_Var2 == -1) break;
      *(undefined1 **)(&stack0xfffffff4 + iVar1) = &stack0x00000000 + iVar1;
      sVar3 = read(arg0,&stack0x00000000 + iVar1,__nbytes);
      if (((sVar3 != __nbytes) ||
          (_Var2 = lseek(arg0,__offset + *(int *)(&stack0xfffffff0 + iVar1),0), _Var2 == -1)) ||
         (sVar3 = write(arg0,&stack0x00000000 + iVar1,__nbytes), sVar3 != __nbytes)) break;
    }
  }
  bVar5 = false;
LAB_00013902:
  if (*(int *)(&stack0xffffffec + DAT_00013924 + iVar1) == **(int **)(&stack0xfffffff8 + iVar1)) {
    return bVar5;
  }
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
}


