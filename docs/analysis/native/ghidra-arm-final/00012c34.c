/* Ghidra pseudocode; not original source. CheckS3MiniPhotoEOI */

/* ExifParser::CheckS3MiniPhotoEOI(int) */

undefined8 ExifParser::CheckS3MiniPhotoEOI(int param_1)

{
  __off_t _Var1;
  ssize_t sVar2;
  uint uVar3;
  uint in_r1;
  int __offset;
  undefined4 uStack_1c;
  
  __offset = DAT_00012ca8;
  uStack_1c = in_r1;
  do {
    uStack_1c = uStack_1c & 0xffff;
    _Var1 = lseek(in_r1,__offset,2);
    if ((_Var1 < 1) || (sVar2 = read(in_r1,(void *)((int)&uStack_1c + 2),2), sVar2 != 2)) {
LAB_00012ca4:
      uVar3 = 0;
      goto LAB_00012ca6;
    }
    if (uStack_1c._2_2_ == DAT_00012cac) {
      uStack_1c._0_2_ = (ushort)(byte)uStack_1c;
      _Var1 = lseek(in_r1,-3,1);
      if ((_Var1 < 1) || (sVar2 = read(in_r1,(void *)((int)&uStack_1c + 1),1), sVar2 != 1))
      goto LAB_00012ca4;
      uVar3 = (uint)(uStack_1c._1_1_ != -1);
      goto LAB_00012ca6;
    }
    if (uStack_1c._2_2_ != 0) goto LAB_00012ca4;
    __offset = __offset + -2;
  } while (__offset != DAT_00012cb0);
  uVar3 = 0;
LAB_00012ca6:
  return CONCAT44(param_1,uVar3);
}


