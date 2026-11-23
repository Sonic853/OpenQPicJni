/* Ghidra pseudocode; not original source. _Unwind_GetLanguageSpecificData */

int _Unwind_GetLanguageSpecificData(void)

{
  int iVar1;
  
  iVar1 = FUN_0001718c();
  return *(int *)(iVar1 + 0x4c) + 4 + (*(byte *)(*(int *)(iVar1 + 0x4c) + 7) + 1) * 4;
}


