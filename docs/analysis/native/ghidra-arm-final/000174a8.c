/* Ghidra pseudocode; not original source. free */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void free(void *__ptr)

{
  (*(operator_delete + DAT_000174b0))(__ptr);
  return;
}


