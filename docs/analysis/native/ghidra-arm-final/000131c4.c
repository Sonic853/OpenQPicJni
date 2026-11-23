/* Ghidra pseudocode; not original source. Get32S */

/* ExifParser::Get32S(unsigned char const*) const */

int ExifParser::Get32S(void *arg0,void *arg1)

{
  uint uVar1;
  
  if (*(char *)((int)arg0 + 4) == '\0') {
    uVar1 = (uint)*(byte *)((int)arg1 + 3) << 0x18 | (uint)*(byte *)((int)arg1 + 2) << 0x10 |
            (uint)*(byte *)arg1 | (uint)*(byte *)((int)arg1 + 1) << 8;
  }
  else {
    uVar1 = (uint)*(byte *)arg1 << 0x18 | (uint)*(byte *)((int)arg1 + 1) << 0x10 |
            (uint)*(byte *)((int)arg1 + 3) | (uint)*(byte *)((int)arg1 + 2) << 8;
  }
  return uVar1;
}


