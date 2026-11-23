/* Ghidra pseudocode; not original source. __stack_chk_fail */

void __stack_chk_fail(void)

{
  (*(malloc + DAT_00017510))();
  return;
}


