/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fsInitExtensions */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

void Java_com_alensw_jni_JniUtils_fsInitExtensions(void **arg0,void *arg1,int arg2,void *arg3)

{
  char *pcVar1;
  byte *pbVar2;
  char cVar3;
  void *pvVar4;
  char *pcVar5;
  void *pvVar6;
  char *__s;
  size_t sVar7;
  char *pcVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  int iVar12;
  char *pcVar13;
  undefined4 *puVar14;
  bool bVar15;
  byte bVar16;
  
  bVar16 = 0;
  puVar14 = (undefined4 *)(arg2 + 8);
  if (arg2 != 0) {
    iVar12 = 0;
    do {
      pvVar6 = (void *)puVar14[iVar12];
      while (pvVar6 != (void *)0x0) {
        pvVar4 = *(void **)((int)pvVar6 + 8);
        operator_delete(pvVar6);
        pvVar6 = pvVar4;
      }
      iVar12 = iVar12 + 1;
    } while (iVar12 != 0x100);
    bVar15 = ((uint)puVar14 & 1) != 0;
    uVar11 = 0x400;
    if (bVar15) {
      uVar11 = 0x3ff;
      *(undefined1 *)(arg2 + 8) = 0;
      puVar14 = (undefined4 *)(arg2 + 9);
    }
    if (((uint)puVar14 & 2) != 0) {
      *(undefined2 *)puVar14 = 0;
      uVar11 = uVar11 - 2;
      puVar14 = (undefined4 *)((int)puVar14 + 2);
    }
    for (uVar10 = uVar11 >> 2; uVar10 != 0; uVar10 = uVar10 - 1) {
      *puVar14 = 0;
      puVar14 = puVar14 + (uint)bVar16 * -2 + 1;
    }
    if ((uVar11 & 2) != 0) {
      *(undefined2 *)puVar14 = 0;
      puVar14 = (undefined4 *)((int)puVar14 + 2);
    }
    if (bVar15) {
      *(undefined1 *)puVar14 = 0;
    }
    __s = (char *)(**(code **)((int)*arg0 + 0x2a4))(arg0,arg3,0);
    if (__s != (char *)0x0) {
      sVar7 = strlen(__s);
      pcVar1 = __s + sVar7;
      pcVar13 = pcVar1;
      if (__s < pcVar1) {
        cVar3 = *__s;
        pcVar13 = __s;
        while ((cVar3 != '/' && (pcVar13 = pcVar13 + 1, pcVar13 != pcVar1))) {
          cVar3 = *pcVar13;
        }
      }
joined_r0x00014d2f:
      pcVar5 = pcVar13;
      if (pcVar5 < pcVar1 + -2) {
        cVar3 = pcVar5[1];
        pcVar13 = pcVar5 + 1;
        pcVar8 = pcVar1;
        if (pcVar13 < pcVar1) goto code_r0x00014d44;
        goto LAB_00014d5c;
      }
      (**(code **)((int)*arg0 + 0x2a8))(arg0,arg3,__s);
    }
  }
  return;
code_r0x00014d44:
  if (cVar3 != '/') {
    do {
      pcVar13 = pcVar13 + 1;
      pcVar8 = pcVar13;
      if (pcVar13 == pcVar1) break;
    } while (*pcVar13 != '/');
LAB_00014d5c:
    pcVar13 = pcVar8;
    if ((cVar3 == 'V') || (cVar3 == 'I')) {
      iVar12 = (int)pcVar8 - (int)(pcVar5 + 2);
      if (0 < iVar12) {
        pcVar8 = operator_new(0xc);
        if (4 < iVar12) {
          iVar12 = 4;
        }
        *pcVar8 = cVar3;
        iVar9 = 0;
        uVar11 = 0;
        do {
          pbVar2 = (byte *)(pcVar5 + 2 + iVar9);
          cVar3 = (char)iVar9;
          iVar9 = iVar9 + 1;
          uVar11 = uVar11 | (int)(char)(*pbVar2 | 0x20) << (cVar3 * '\b' & 0x1fU);
        } while (iVar9 < iVar12);
        *(uint *)(pcVar8 + 4) = uVar11;
        pcVar8[8] = '\0';
        pcVar8[9] = '\0';
        pcVar8[10] = '\0';
        pcVar8[0xb] = '\0';
        iVar12 = arg2 + (uVar11 >> 0x18) * 4;
        iVar9 = *(int *)(iVar12 + 8);
        if (iVar9 == 0) {
          *(char **)(iVar12 + 8) = pcVar8;
        }
        else {
          do {
            iVar12 = iVar9;
            iVar9 = *(int *)(iVar12 + 8);
          } while (iVar9 != 0);
          *(char **)(iVar12 + 8) = pcVar8;
        }
      }
    }
  }
  goto joined_r0x00014d2f;
}


