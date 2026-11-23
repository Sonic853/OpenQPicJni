/* Ghidra pseudocode; not original source. RemoveAll */

/* ArrayT<GifImage::Frame>::RemoveAll() */

void ArrayT<GifImage::Frame>::RemoveAll(void *arg0)

{
  if (*(void **)((int)arg0 + 0xc) != (void *)0x0) {
    free(*(void **)((int)arg0 + 0xc));
  }
  *(undefined4 *)((int)arg0 + 0xc) = 0;
  *(undefined4 *)((int)arg0 + 8) = 0;
  *(undefined4 *)((int)arg0 + 4) = 0;
  return;
}


