/* Ghidra pseudocode; not original source. FillIntEntry */

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00012dcc) */
/* WARNING: Removing unreachable block (ram,0x00012dcc) */
/* ExifParser::FillIntEntry(unsigned short, unsigned short, unsigned int, unsigned char*) */

void __thiscall
ExifParser::FillIntEntry(ExifParser *this,ushort param_1,ushort param_2,uint param_3,uchar *param_4)

{
  FUN_00012b86(this[4],param_4,param_1,param_3,param_3);
  FUN_00012b86(this[4],param_4 + 2,param_2);
  FUN_00012b9a(this[4],param_4 + 4,1);
  switch(param_2) {
  case 1:
  case 6:
    param_4[8] = (uchar)param_3;
    break;
  case 3:
  case 8:
    FUN_00012b86(this[4],param_4 + 8,param_3 & 0xffff);
    break;
  case 4:
  case 9:
    FUN_00012b9a(this[4],param_4 + 8,param_3);
  }
  return;
}


