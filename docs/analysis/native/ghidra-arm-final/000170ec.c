/* Ghidra pseudocode; not original source. _Unwind_ForcedUnwind */

void _Unwind_ForcedUnwind(void)

{
  code *UNRECOVERED_JUMPTABLE;
  
  __gnu_Unwind_ForcedUnwind();
                    /* WARNING: Could not recover jumptable at 0x00017114. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*UNRECOVERED_JUMPTABLE)();
  return;
}


