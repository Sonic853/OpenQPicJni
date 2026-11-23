/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifOpenFD */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

int Java_com_alensw_jni_JniUtils_exifOpenFD(void **arg0,void *arg1,int arg2,uchar arg3)

{
  void *pvVar1;
  uchar uVar2;
  int *arg0_00;
  __off_t __offset;
  uint uVar3;
  uint uVar4;
  int *piVar5;
  int iVar6;
  bool bVar7;
  byte bVar8;
  
  bVar8 = 0;
  piVar5 = (int *)0x0;
  if (arg2 != -1) {
    arg0_00 = operator_new(0x40);
    bVar7 = ((uint)arg0_00 & 1) != 0;
    uVar4 = 0x40;
    piVar5 = arg0_00;
    if (bVar7) {
      *(undefined1 *)arg0_00 = 0;
      piVar5 = (int *)((int)arg0_00 + 1);
      uVar4 = 0x3f;
    }
    if (((uint)piVar5 & 2) != 0) {
      *(undefined2 *)piVar5 = 0;
      uVar4 = uVar4 - 2;
      piVar5 = (int *)((int)piVar5 + 2);
    }
    for (uVar3 = uVar4 >> 2; uVar3 != 0; uVar3 = uVar3 - 1) {
      *piVar5 = 0;
      piVar5 = piVar5 + (uint)bVar8 * -2 + 1;
    }
    if ((uVar4 & 2) != 0) {
      *(undefined2 *)piVar5 = 0;
      piVar5 = (int *)((int)piVar5 + 2);
    }
    if (bVar7) {
      *(undefined1 *)piVar5 = 0;
    }
    *arg0_00 = -1;
    __offset = lseek(arg2,0,1);
    uVar2 = ExifParser::OpenFD(arg0_00,arg2,arg3 != '\0');
    piVar5 = arg0_00;
    if (uVar2 == '\0') {
      iVar6 = 0;
      do {
        pvVar1 = (void *)arg0_00[iVar6 + 0xc];
        if (pvVar1 != (void *)0x0) {
          if (*(void **)((int)pvVar1 + 0xc) != (void *)0x0) {
            free(*(void **)((int)pvVar1 + 0xc));
          }
          *(undefined4 *)((int)pvVar1 + 0xc) = 0;
          *(undefined4 *)((int)pvVar1 + 8) = 0;
          *(undefined4 *)((int)pvVar1 + 4) = 0;
          operator_delete(pvVar1);
          arg0_00[iVar6 + 0xc] = 0;
        }
        iVar6 = iVar6 + 1;
      } while (iVar6 != 4);
      if ((void *)arg0_00[0xb] != (void *)0x0) {
        free((void *)arg0_00[0xb]);
        arg0_00[0xb] = 0;
        arg0_00[10] = 0;
      }
      if (*arg0_00 != -1) {
        close(*arg0_00);
        *arg0_00 = -1;
      }
      *(undefined1 *)((int)arg0_00 + 5) = 0;
      *(undefined1 *)((int)arg0_00 + 6) = 0;
      arg0_00[2] = 0;
      arg0_00[3] = 0;
      arg0_00[4] = 0;
      arg0_00[5] = 0;
      arg0_00[6] = 0;
      arg0_00[7] = 0;
      arg0_00[9] = 0;
      piVar5 = (int *)0x0;
      operator_delete(arg0_00);
    }
    if (__offset != -1) {
      lseek(arg2,__offset,0);
    }
  }
  return (int)piVar5;
}


