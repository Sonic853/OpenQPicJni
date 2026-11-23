/* Ghidra pseudocode; not original source. readdir */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

dirent * readdir(DIR *__dirp)

{
  dirent *pdVar1;
  
  pdVar1 = (dirent *)(*(stat + DAT_000175b0))(__dirp);
  return pdVar1;
}


