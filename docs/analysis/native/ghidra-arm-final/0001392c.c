/* Ghidra pseudocode; not original source. SaveExif */

/* ExifParser::SaveExif(int, unsigned int, unsigned char const*, unsigned int, int) */

uchar ExifParser::SaveExif(int arg0,int arg1,void *arg2,int arg3,int arg4)

{
  uchar uVar1;
  ssize_t sVar2;
  __off_t _Var3;
  uint uVar4;
  int __offset;
  undefined4 uStack_1c;
  void *pvStack_18;
  
  if (((arg0 != -1) && (arg2 != (void *)0x0)) && (arg3 != 0)) {
    __offset = 2;
    if (4 < (uint)arg1) {
      __offset = arg1 + -4;
    }
    uStack_1c = arg1;
    pvStack_18 = arg2;
    if (arg4 < 1) {
      _Var3 = lseek(arg0,__offset,0);
      if (_Var3 == __offset) goto LAB_0001395e;
    }
    else {
      uVar1 = GrowFile(arg0,__offset,arg4);
      if (uVar1 != '\0') {
LAB_0001395e:
        memcpy(&uStack_1c,(void *)(DAT_000139b0 + 0x139a7),4);
        uVar4 = arg3 + 2U & 0xffff;
        uStack_1c = CONCAT13((char)uVar4,CONCAT12((char)(uVar4 >> 8),(undefined2)uStack_1c));
        sVar2 = write(arg0,&uStack_1c,4);
        if (sVar2 != 4) {
          return '\0';
        }
        sVar2 = write(arg0,arg2,arg3);
        return sVar2 == arg3;
      }
    }
  }
  return '\0';
}


