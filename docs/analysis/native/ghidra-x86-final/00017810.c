/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifClose */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

void Java_com_alensw_jni_JniUtils_gifClose(void **arg0,void *arg1,int arg2)

{
  void *__ptr;
  void *__ptr_00;
  int iVar1;
  int iVar2;
  
  if (arg2 != 0) {
    if (*(void **)arg2 != (void *)0x0) {
      munmap(*(void **)arg2,*(size_t *)(arg2 + 4));
      *(undefined4 *)arg2 = 0;
      *(undefined4 *)(arg2 + 4) = 0;
    }
    if (*(void **)(arg2 + 0x25) != (void *)0x0) {
      operator_delete(*(void **)(arg2 + 0x25));
      *(undefined4 *)(arg2 + 0x25) = 0;
    }
    if (*(void **)(arg2 + 0x21) != (void *)0x0) {
      free(*(void **)(arg2 + 0x21));
      *(undefined4 *)(arg2 + 0x21) = 0;
    }
    __ptr_00 = *(void **)(arg2 + 0x35);
    iVar1 = *(int *)(arg2 + 0x31) + -1;
    if (-1 < iVar1) {
      iVar2 = iVar1 * 0x28;
      do {
        __ptr = *(void **)((int)__ptr_00 + iVar2 + 0x1c);
        if (__ptr != (void *)0x0) {
          free(__ptr);
          *(undefined4 *)((int)__ptr_00 + iVar2 + 0x1c) = 0;
          __ptr_00 = *(void **)(arg2 + 0x35);
        }
        iVar1 = iVar1 + -1;
        iVar2 = iVar2 + -0x28;
      } while (iVar1 != -1);
    }
    if (__ptr_00 != (void *)0x0) {
      free(__ptr_00);
    }
    *(undefined4 *)(arg2 + 0xc) = 0;
    *(undefined4 *)(arg2 + 0x10) = 0;
    *(undefined4 *)(arg2 + 0x14) = 0;
    *(undefined4 *)(arg2 + 0x35) = 0;
    *(undefined4 *)(arg2 + 0x31) = 0;
    *(undefined4 *)(arg2 + 0x2d) = 0;
    operator_delete((void *)arg2);
  }
  return;
}


