/* Ghidra pseudocode; not original source. memcmp */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

int memcmp(void *__s1,void *__s2,size_t __n)

{
  int iVar1;
  
  iVar1 = (*(__gnu_Unwind_Find_exidx + DAT_00017670))(__s1);
  return iVar1;
}


