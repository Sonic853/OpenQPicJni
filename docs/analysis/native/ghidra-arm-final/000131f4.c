/* Ghidra pseudocode; not original source. GetIntValue */

/* WARNING: Function: __gnu_thumb1_case_uqi replaced with injection: switch8_r0 */
/* WARNING (jumptable): Removing unreachable block (ram,0x00013200) */
/* WARNING: Removing unreachable block (ram,0x00013200) */
/* ExifParser::GetIntValue(ExifTag const&) const */

int ExifParser::GetIntValue(void *arg0,void *arg1)

{
  short sVar1;
  uint uVar2;
  
  switch(*(undefined2 *)((int)arg1 + 2)) {
  case 1:
  case 6:
    uVar2 = (uint)**(byte **)((int)arg1 + 0xc);
    break;
  default:
    uVar2 = 0;
    break;
  case 3:
    uVar2 = FUN_00012b70(*(undefined1 *)((int)arg0 + 4),*(undefined4 *)((int)arg1 + 0xc));
    break;
  case 4:
    uVar2 = Get32U(arg0,*(void **)((int)arg1 + 0xc));
    break;
  case 8:
    sVar1 = FUN_00012b70(*(undefined1 *)((int)arg0 + 4),*(undefined4 *)((int)arg1 + 0xc));
    uVar2 = (uint)sVar1;
    break;
  case 9:
    uVar2 = Get32S(arg0,*(void **)((int)arg1 + 0xc));
  }
  return uVar2;
}


