/* Ghidra pseudocode; not original source. RebuildTag */

/* ExifParser::RebuildTag(ExifTag&, unsigned char*, unsigned char*&, unsigned int&) */

undefined8 __thiscall
ExifParser::RebuildTag
          (ExifParser *this,ExifTag *param_1,uchar *param_2,uchar **param_3,uint *param_4)

{
  uchar *__dest;
  
  FUN_00012b86(this[4],*param_3,*(undefined2 *)param_1);
  FUN_00012b86(this[4],*param_3 + 2,*(undefined2 *)(param_1 + 2));
  FUN_00012b9a(this[4],*param_3 + 4,*(undefined4 *)(param_1 + 4));
  __dest = *param_3 + 8;
  *param_3 = __dest;
  if (*(uint *)(param_1 + 8) < 5) {
    memcpy(__dest,*(void **)(param_1 + 0xc),4);
    *(uchar **)(param_1 + 0xc) = *param_3;
  }
  else {
    FUN_00012b9a(this[4],__dest,*param_4);
    memcpy(param_2 + *param_4,*(void **)(param_1 + 0xc),*(size_t *)(param_1 + 8));
    *(uchar **)(param_1 + 0xc) = param_2 + *param_4;
    *param_4 = *param_4 + *(int *)(param_1 + 8);
  }
  *param_3 = *param_3 + 4;
  return CONCAT44(param_2,this);
}


