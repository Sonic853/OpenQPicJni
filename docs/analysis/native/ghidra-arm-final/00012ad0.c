/* Ghidra pseudocode; not original source. abort */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void abort(void)

{
  (*(code *)PTR_abort_00018ff4)();
  return;
}


