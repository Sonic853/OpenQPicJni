/* Ghidra pseudocode; not original source. abort */

/* WARNING: Unknown calling convention -- yet parameter storage is locked */

void abort(void)

{
  (*(restore_core_regs + DAT_000176e0))();
  return;
}


