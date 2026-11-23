/* Ghidra pseudocode; not original source. SetLength */

/* StringT<char>::SetLength(int) */

void __thiscall StringT<char>::SetLength(StringT<char> *this,int param_1)

{
  if (param_1 < *(int *)(this + 8)) {
    *(int *)(this + 8) = param_1;
    *(undefined1 *)(*(int *)(this + 0xc) + param_1) = 0;
  }
  return;
}


