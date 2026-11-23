/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifOpenFD */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

int Java_com_alensw_jni_JniUtils_gifOpenFD(void **arg0,void *arg1,int arg2,uchar arg3)

{
  ushort uVar1;
  void *__ptr;
  uchar uVar2;
  undefined4 *arg0_00;
  __off_t __offset;
  uint __len;
  void *pvVar3;
  int iVar4;
  int iVar5;
  uint *puVar6;
  byte *pbVar7;
  uint *puVar8;
  undefined4 *puVar9;
  
  if (arg2 == -1) {
    return 0;
  }
  arg0_00 = operator_new(0x39);
  *(undefined4 *)((int)arg0_00 + 0x29) = 0;
  *(undefined4 *)((int)arg0_00 + 0x2d) = 0;
  *(undefined4 *)((int)arg0_00 + 0x31) = 0;
  *(undefined4 *)((int)arg0_00 + 0x35) = 0;
  *arg0_00 = 0;
  arg0_00[1] = 0;
  arg0_00[2] = 0;
  arg0_00[3] = 0;
  arg0_00[4] = 0;
  arg0_00[5] = 0;
  arg0_00[6] = 0;
  *(undefined4 *)((int)arg0_00 + 0x1d) = 0;
  *(bool *)(arg0_00 + 7) = arg3 != '\0';
  *(undefined4 *)((int)arg0_00 + 0x21) = 0;
  *(undefined4 *)((int)arg0_00 + 0x25) = 0;
  __offset = lseek(arg2,0,1);
  __len = lseek(arg2,0,2);
  lseek(arg2,0,0);
  pvVar3 = mmap((void *)0x0,__len,1,2,arg2,0);
  *arg0_00 = pvVar3;
  arg0_00[1] = __len;
  arg0_00[2] = 0;
  if ((pvVar3 != (void *)0x0) && (0xd < __len)) {
    arg0_00[6] = 0;
    *(undefined4 *)((int)arg0_00 + 0x1d) = 0;
    *(undefined4 *)((int)arg0_00 + 0x21) = 0;
    iVar4 = memcmp(pvVar3,&DAT_00018e44,3);
    if (iVar4 == 0) {
      iVar4 = memcmp((void *)((int)pvVar3 + 3),&DAT_00018e48,3);
      if ((iVar4 == 0) || (iVar4 = memcmp((void *)((int)pvVar3 + 3),&DAT_00018e4c,3), iVar4 == 0)) {
        iVar4 = 0xd;
        iVar5 = (int)(uint)*(byte *)((int)pvVar3 + 10) >> 7;
        if (iVar5 != 0) {
          iVar5 = iVar5 << (*(byte *)((int)pvVar3 + 10) & 7) + 1;
          pbVar7 = (byte *)((int)pvVar3 + 0xd);
          *(int *)((int)arg0_00 + 0x1d) = iVar5;
          if (((byte *)(__len + (int)pvVar3) < pbVar7 + iVar5 * 3) ||
             (puVar6 = malloc(iVar5 << 2), puVar6 == (uint *)0x0)) goto LAB_00017600;
          if (*(char *)(arg0_00 + 7) == '\0') {
            iVar4 = 0;
            puVar8 = puVar6;
            do {
              iVar4 = iVar4 + 1;
              *puVar8 = pbVar7[2] | 0xff000000 | (uint)*pbVar7 << 0x10 | (uint)pbVar7[1] << 8;
              pbVar7 = pbVar7 + 3;
              puVar8 = puVar8 + 1;
            } while (iVar4 < iVar5);
          }
          else {
            iVar4 = 0;
            puVar8 = puVar6;
            do {
              iVar4 = iVar4 + 1;
              *puVar8 = *pbVar7 | 0xff000000 | (uint)pbVar7[2] << 0x10 | (uint)pbVar7[1] << 8;
              pbVar7 = pbVar7 + 3;
              puVar8 = puVar8 + 1;
            } while (iVar4 < iVar5);
          }
          *(uint **)((int)arg0_00 + 0x21) = puVar6;
          if ((int)(uint)*(byte *)((int)pvVar3 + 0xb) < *(int *)((int)arg0_00 + 0x1d)) {
            arg0_00[6] = puVar6[*(byte *)((int)pvVar3 + 0xb)];
          }
          iVar4 = *(int *)((int)arg0_00 + 0x1d) * 3 + 0xd;
        }
        uVar1 = *(ushort *)((int)pvVar3 + 6);
        arg0_00[2] = iVar4;
        arg0_00[3] = (uint)uVar1;
        arg0_00[4] = (uint)*(ushort *)((int)pvVar3 + 8);
        do {
          uVar2 = GifImage::FindNextFrame(arg0_00);
        } while (uVar2 != '\0');
        puVar9 = arg0_00;
        if (0 < *(int *)((int)arg0_00 + 0x31)) goto LAB_000176df;
        pvVar3 = (void *)*arg0_00;
      }
    }
  }
LAB_00017600:
  if (pvVar3 != (void *)0x0) {
    munmap(pvVar3,arg0_00[1]);
    *arg0_00 = 0;
    arg0_00[1] = 0;
  }
  if (*(void **)((int)arg0_00 + 0x25) != (void *)0x0) {
    operator_delete(*(void **)((int)arg0_00 + 0x25));
    *(undefined4 *)((int)arg0_00 + 0x25) = 0;
  }
  if (*(void **)((int)arg0_00 + 0x21) != (void *)0x0) {
    free(*(void **)((int)arg0_00 + 0x21));
    *(undefined4 *)((int)arg0_00 + 0x21) = 0;
  }
  pvVar3 = *(void **)((int)arg0_00 + 0x35);
  iVar4 = *(int *)((int)arg0_00 + 0x31) + -1;
  if (-1 < iVar4) {
    iVar5 = iVar4 * 0x28;
    do {
      __ptr = *(void **)((int)pvVar3 + iVar5 + 0x1c);
      if (__ptr != (void *)0x0) {
        free(__ptr);
        *(undefined4 *)((int)pvVar3 + iVar5 + 0x1c) = 0;
        pvVar3 = *(void **)((int)arg0_00 + 0x35);
      }
      iVar4 = iVar4 + -1;
      iVar5 = iVar5 + -0x28;
    } while (iVar4 != -1);
  }
  if (pvVar3 != (void *)0x0) {
    free(pvVar3);
  }
  arg0_00[3] = 0;
  arg0_00[4] = 0;
  arg0_00[5] = 0;
  *(undefined4 *)((int)arg0_00 + 0x35) = 0;
  *(undefined4 *)((int)arg0_00 + 0x31) = 0;
  *(undefined4 *)((int)arg0_00 + 0x2d) = 0;
  puVar9 = (undefined4 *)0x0;
  operator_delete(arg0_00);
LAB_000176df:
  if (__offset != -1) {
    lseek(arg2,__offset,0);
  }
  return (int)puVar9;
}


