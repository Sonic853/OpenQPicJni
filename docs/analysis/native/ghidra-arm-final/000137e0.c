/* Ghidra pseudocode; not original source. GetRealValue */

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x000137ec) */
/* WARNING: Removing unreachable block (ram,0x000137ec) */
/* ExifParser::GetRealValue(unsigned short, unsigned char const*, unsigned char const*) const */

double ExifParser::GetRealValue(void *arg0,ushort arg1,void *arg2,void *arg3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  double in_d0;
  double extraout_d0;
  undefined4 extraout_s1;
  undefined4 extraout_s1_00;
  undefined8 uVar4;
  undefined8 uVar5;
  
  switch(arg1) {
  case 5:
  case 10:
    if ((void *)((int)arg2 + 8U) <= arg3) {
      iVar1 = Get32S(arg0,arg2);
      iVar2 = Get32S(arg0,(void *)((int)arg2 + 4));
      in_d0 = extraout_d0;
      if (iVar2 != 0) {
        uVar4 = __floatsidf(iVar1);
        uVar5 = __floatsidf(iVar2);
        uVar3 = __divdf3((int)uVar4,(int)((ulonglong)uVar4 >> 0x20),(int)uVar5,
                         (int)((ulonglong)uVar5 >> 0x20),arg3);
        return (double)CONCAT44(extraout_s1,uVar3);
      }
    }
    break;
  case 0xb:
    if ((void *)((int)arg2 + 4U) <= arg3) {
      uVar3 = __extendsfdf2(*(undefined4 *)arg2);
      return (double)CONCAT44(extraout_s1_00,uVar3);
    }
    break;
  case 0xc:
    if ((void *)((int)arg2 + 8U) <= arg3) {
      return in_d0;
    }
  }
  return in_d0;
}


