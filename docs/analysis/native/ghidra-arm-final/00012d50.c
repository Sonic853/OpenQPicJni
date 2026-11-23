/* Ghidra pseudocode; not original source. FUN_00012d50 */

void * FUN_00012d50(void *param_1,int param_2,int param_3)

{
  void *pvVar1;
  void *pvVar2;
  int arg2;
  
  arg2 = 0;
  if (param_3 != 0) {
    arg2 = 3;
  }
  pvVar1 = ExifParser::FindTag(param_1,param_2,arg2);
  pvVar2 = pvVar1;
  if ((pvVar1 == (void *)0x0) &&
     (((param_3 != 0 || (pvVar2 = ExifParser::FindTag(param_1,param_2,2), pvVar2 == (void *)0x0)) &&
      (pvVar2 = pvVar1, DAT_00012d94 < param_2)))) {
    pvVar2 = ExifParser::FindTag(param_1,param_2,1);
  }
  return pvVar2;
}


