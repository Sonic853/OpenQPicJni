/* Ghidra pseudocode; not original source. Close */

/* ExifParser::Close() */

void ExifParser::Close(void *arg0)

{
  void *pvVar1;
  int local_1c;
  
  local_1c = 0;
  do {
    pvVar1 = *(void **)((int)arg0 + local_1c + 0x30);
    if (pvVar1 != (void *)0x0) {
      if (*(void **)((int)pvVar1 + 0xc) != (void *)0x0) {
        free(*(void **)((int)pvVar1 + 0xc));
      }
      *(undefined4 *)((int)pvVar1 + 0xc) = 0;
      *(undefined4 *)((int)pvVar1 + 8) = 0;
      *(undefined4 *)((int)pvVar1 + 4) = 0;
      operator_delete(pvVar1);
      *(undefined4 *)((int)arg0 + local_1c + 0x30) = 0;
    }
    local_1c = local_1c + 4;
  } while (local_1c != 0x10);
  if (*(void **)((int)arg0 + 0x2c) != (void *)0x0) {
    free(*(void **)((int)arg0 + 0x2c));
    *(undefined4 *)((int)arg0 + 0x2c) = 0;
    *(undefined4 *)((int)arg0 + 0x28) = 0;
  }
  if (*(int *)arg0 != -1) {
    close(*(int *)arg0);
    *(undefined4 *)arg0 = 0xffffffff;
  }
  *(undefined1 *)((int)arg0 + 5) = 0;
  *(undefined1 *)((int)arg0 + 6) = 0;
  *(undefined4 *)((int)arg0 + 8) = 0;
  *(undefined4 *)((int)arg0 + 0xc) = 0;
  *(undefined4 *)((int)arg0 + 0x10) = 0;
  *(undefined4 *)((int)arg0 + 0x14) = 0;
  *(undefined4 *)((int)arg0 + 0x18) = 0;
  *(undefined4 *)((int)arg0 + 0x1c) = 0;
  *(undefined4 *)((int)arg0 + 0x24) = 0;
  return;
}


