/* Ghidra pseudocode; not original source. Close */

/* GifImage::Close() */

void GifImage::Close(void *arg0)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (*(void **)arg0 != (void *)0x0) {
    munmap(*(void **)arg0,*(size_t *)((int)arg0 + 4));
    *(undefined1 *)arg0 = 0;
    *(undefined1 *)((int)arg0 + 1) = 0;
    *(undefined1 *)((int)arg0 + 2) = 0;
    *(undefined1 *)((int)arg0 + 3) = 0;
    *(undefined1 *)((int)arg0 + 4) = 0;
    *(undefined1 *)((int)arg0 + 5) = 0;
    *(undefined1 *)((int)arg0 + 6) = 0;
    *(undefined1 *)((int)arg0 + 7) = 0;
  }
  if (*(void **)((int)arg0 + 0x25) != (void *)0x0) {
    operator_delete(*(void **)((int)arg0 + 0x25));
    *(undefined1 *)((int)arg0 + 0x25) = 0;
    *(undefined1 *)((int)arg0 + 0x26) = 0;
    *(undefined1 *)((int)arg0 + 0x27) = 0;
    *(undefined1 *)((int)arg0 + 0x28) = 0;
  }
  if (*(void **)((int)arg0 + 0x21) != (void *)0x0) {
    free(*(void **)((int)arg0 + 0x21));
    *(undefined1 *)((int)arg0 + 0x21) = 0;
    *(undefined1 *)((int)arg0 + 0x22) = 0;
    *(undefined1 *)((int)arg0 + 0x23) = 0;
    *(undefined1 *)((int)arg0 + 0x24) = 0;
  }
  iVar2 = *(int *)((int)arg0 + 0x31) + -1;
  iVar3 = iVar2 * 0x28;
  for (; -1 < iVar2; iVar2 = iVar2 + -1) {
    iVar1 = *(int *)((int)arg0 + 0x35) + iVar3;
    if (*(void **)(iVar1 + 0x1c) != (void *)0x0) {
      free(*(void **)(iVar1 + 0x1c));
      *(undefined1 *)(iVar1 + 0x1c) = 0;
      *(undefined1 *)(iVar1 + 0x1d) = 0;
      *(undefined1 *)(iVar1 + 0x1e) = 0;
      *(undefined1 *)(iVar1 + 0x1f) = 0;
    }
    iVar3 = iVar3 + -0x28;
  }
  ArrayT<GifImage::Frame>::RemoveAll((void *)((int)arg0 + 0x29));
  *(undefined1 *)((int)arg0 + 0xc) = 0;
  *(undefined1 *)((int)arg0 + 0xd) = 0;
  *(undefined1 *)((int)arg0 + 0xe) = 0;
  *(undefined1 *)((int)arg0 + 0xf) = 0;
  *(undefined1 *)((int)arg0 + 0x10) = 0;
  *(undefined1 *)((int)arg0 + 0x11) = 0;
  *(undefined1 *)((int)arg0 + 0x12) = 0;
  *(undefined1 *)((int)arg0 + 0x13) = 0;
  *(undefined1 *)((int)arg0 + 0x14) = 0;
  *(undefined1 *)((int)arg0 + 0x15) = 0;
  *(undefined1 *)((int)arg0 + 0x16) = 0;
  *(undefined1 *)((int)arg0 + 0x17) = 0;
  return;
}


