/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifClose */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

void Java_com_alensw_jni_JniUtils_exifClose(void **arg0,void *arg1,int arg2)

{
  void *pvVar1;
  int iVar2;
  
  if (arg2 != 0) {
    iVar2 = 0;
    do {
      pvVar1 = *(void **)(arg2 + 0x30 + iVar2 * 4);
      if (pvVar1 != (void *)0x0) {
        if (*(void **)((int)pvVar1 + 0xc) != (void *)0x0) {
          free(*(void **)((int)pvVar1 + 0xc));
        }
        *(undefined4 *)((int)pvVar1 + 0xc) = 0;
        *(undefined4 *)((int)pvVar1 + 8) = 0;
        *(undefined4 *)((int)pvVar1 + 4) = 0;
        operator_delete(pvVar1);
        *(undefined4 *)(arg2 + 0x30 + iVar2 * 4) = 0;
      }
      iVar2 = iVar2 + 1;
    } while (iVar2 != 4);
    if (*(void **)(arg2 + 0x2c) != (void *)0x0) {
      free(*(void **)(arg2 + 0x2c));
      *(undefined4 *)(arg2 + 0x2c) = 0;
      *(undefined4 *)(arg2 + 0x28) = 0;
    }
    if (*(int *)arg2 != -1) {
      close(*(int *)arg2);
      *(undefined4 *)arg2 = 0xffffffff;
    }
    *(undefined1 *)(arg2 + 5) = 0;
    *(undefined1 *)(arg2 + 6) = 0;
    *(undefined4 *)(arg2 + 8) = 0;
    *(undefined4 *)(arg2 + 0xc) = 0;
    *(undefined4 *)(arg2 + 0x10) = 0;
    *(undefined4 *)(arg2 + 0x14) = 0;
    *(undefined4 *)(arg2 + 0x18) = 0;
    *(undefined4 *)(arg2 + 0x1c) = 0;
    *(undefined4 *)(arg2 + 0x24) = 0;
    operator_delete((void *)arg2);
  }
  return;
}


