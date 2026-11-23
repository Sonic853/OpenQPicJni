/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifGetValue */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

void * Java_com_alensw_jni_JniUtils_exifGetValue
                 (void **arg0,void *arg1,int arg2,int arg3,uchar arg4)

{
  char *pcVar1;
  ushort uVar2;
  char *arg1_00;
  double *pdVar3;
  short *psVar4;
  ushort *puVar5;
  int iVar6;
  void *pvVar7;
  int iVar8;
  uint uVar9;
  uint uVar10;
  byte *pbVar11;
  double *pdVar12;
  bool bVar13;
  double arg1_01;
  
  if (arg2 == 0) {
    return (void *)0x0;
  }
  iVar6 = *(int *)(arg2 + 0x30 + ((int)((uint)(arg4 != '\0') << 0x1f) >> 0x1f & 3U) * 4);
  if ((iVar6 == 0) || (*(int *)(iVar6 + 8) < 1)) {
    bVar13 = true;
    puVar5 = (ushort *)0x0;
LAB_00013d42:
    if ((bool)(arg4 == '\0' & bVar13)) {
      iVar6 = *(int *)(arg2 + 0x38);
      bVar13 = true;
      if ((iVar6 == 0) || (*(int *)(iVar6 + 8) < 1)) {
        puVar5 = (ushort *)0x0;
      }
      else {
        puVar5 = *(ushort **)(iVar6 + 0xc);
        if (arg3 == (uint)*puVar5) goto LAB_00013e10;
        iVar8 = 0;
        do {
          puVar5 = puVar5 + 8;
          iVar8 = iVar8 + 1;
          if (iVar8 == *(int *)(iVar6 + 8)) {
            puVar5 = (ushort *)0x0;
            goto LAB_00013db2;
          }
        } while (arg3 != (uint)*puVar5);
        bVar13 = puVar5 == (ushort *)0x0;
      }
    }
LAB_00013db2:
    if ((bVar13) && (0x7fff < arg3)) {
      iVar6 = *(int *)(arg2 + 0x34);
      if (iVar6 == 0) {
        return (void *)0x0;
      }
      if (*(int *)(iVar6 + 8) < 1) {
        return (void *)0x0;
      }
      puVar5 = *(ushort **)(iVar6 + 0xc);
      if (arg3 != (uint)*puVar5) {
        iVar8 = 0;
        do {
          puVar5 = puVar5 + 8;
          iVar8 = iVar8 + 1;
          if (iVar8 == *(int *)(iVar6 + 8)) {
            return (void *)0x0;
          }
        } while (arg3 != (uint)*puVar5);
      }
    }
  }
  else {
    puVar5 = *(ushort **)(iVar6 + 0xc);
    if (arg3 != (uint)*puVar5) {
      iVar8 = 0;
      do {
        puVar5 = puVar5 + 8;
        iVar8 = iVar8 + 1;
        if (iVar8 == *(int *)(iVar6 + 8)) {
          bVar13 = true;
          puVar5 = (ushort *)0x0;
          goto LAB_00013d42;
        }
      } while (arg3 != (uint)*puVar5);
      bVar13 = puVar5 == (ushort *)0x0;
      goto LAB_00013d42;
    }
  }
LAB_00013e10:
  if (puVar5 == (ushort *)0x0) {
    return (void *)0x0;
  }
  uVar2 = puVar5[1];
  if (0xb < (ushort)(uVar2 - 1)) {
    return (void *)0x0;
  }
  uVar10 = 1 << ((byte)(uVar2 - 1) & 0x1f);
  if ((uVar10 & 0x1ad) == 0) {
    if ((uVar10 & 0xe10) == 0) {
      if ((uVar10 & 2) == 0) {
        return (void *)0x0;
      }
      arg1_00 = *(char **)(puVar5 + 6);
      iVar6 = *(int *)(puVar5 + 4);
      if (0 < iVar6) {
        pcVar1 = arg1_00 + iVar6;
        iVar6 = 0;
        if (((arg1_00 != (char *)0x0) && (*arg1_00 != '\0')) && (arg1_00 + 1 <= pcVar1)) {
          do {
            iVar6 = iVar6 + 1;
            if (arg1_00[iVar6] == '\0') break;
          } while (iVar6 != (int)pcVar1 - (int)arg1_00);
        }
      }
      pvVar7 = NewByteArray(arg0,arg1_00,iVar6);
      return pvVar7;
    }
    pdVar3 = *(double **)(puVar5 + 6);
    pdVar12 = (double *)(*(int *)(puVar5 + 4) + (int)pdVar3);
    if (uVar2 == 10) {
LAB_0001400c:
      if (pdVar3 + 1 <= pdVar12) {
        if (*(char *)(arg2 + 4) == '\0') {
          uVar9 = (int)*(char *)((int)pdVar3 + 3) << 0x18 | (uint)*(byte *)((int)pdVar3 + 2) << 0x10
                  | (uint)*(byte *)pdVar3 | (uint)*(byte *)((int)pdVar3 + 1) << 8;
          uVar10 = (int)*(char *)((int)pdVar3 + 7) << 0x18 |
                   (uint)*(byte *)((int)pdVar3 + 6) << 0x10 | (uint)*(byte *)((int)pdVar3 + 4) |
                   (uint)*(byte *)((int)pdVar3 + 5) << 8;
        }
        else {
          uVar9 = (int)*(char *)pdVar3 << 0x18 | (uint)*(byte *)((int)pdVar3 + 1) << 0x10 |
                  (uint)*(byte *)((int)pdVar3 + 3) | (uint)*(byte *)((int)pdVar3 + 2) << 8;
          uVar10 = (int)*(char *)((int)pdVar3 + 4) << 0x18 |
                   (uint)*(byte *)((int)pdVar3 + 5) << 0x10 | (uint)*(byte *)((int)pdVar3 + 7) |
                   (uint)*(byte *)((int)pdVar3 + 6) << 8;
        }
        if (uVar10 != 0) {
          arg1_01 = (double)(int)uVar9 / (double)(int)uVar10;
          goto LAB_00013f24;
        }
      }
    }
    else if (uVar2 < 0xb) {
      if (uVar2 == 5) goto LAB_0001400c;
    }
    else if (uVar2 == 0xb) {
      if ((double *)((int)pdVar3 + 4U) <= pdVar12) {
        arg1_01 = (double)*(float *)pdVar3;
        goto LAB_00013f24;
      }
    }
    else if ((uVar2 == 0xc) && (pdVar3 + 1 <= pdVar12)) {
      arg1_01 = *pdVar3;
      goto LAB_00013f24;
    }
    arg1_01 = 0.0;
LAB_00013f24:
    pvVar7 = NewDoubleObject(arg0,arg1_01);
    return pvVar7;
  }
  switch(uVar2) {
  default:
    uVar10 = 0;
    break;
  case 1:
    uVar10 = (uint)**(byte **)(puVar5 + 6);
    break;
  case 3:
    puVar5 = *(ushort **)(puVar5 + 6);
    if (*(char *)(arg2 + 4) == '\0') {
      uVar2 = *puVar5;
    }
    else {
      uVar2 = CONCAT11((char)*puVar5,*(undefined1 *)((int)puVar5 + 1));
    }
    uVar10 = (uint)uVar2;
    break;
  case 4:
    pbVar11 = *(byte **)(puVar5 + 6);
    if (*(char *)(arg2 + 4) != '\0') {
      uVar10 = (uint)*pbVar11;
LAB_000140b9:
      uVar10 = uVar10 << 0x18 | (uint)pbVar11[1] << 0x10 | (uint)pbVar11[3] | (uint)pbVar11[2] << 8;
      break;
    }
    uVar10 = (uint)pbVar11[3];
    goto LAB_00013f61;
  case 6:
    uVar10 = (uint)**(char **)(puVar5 + 6);
    break;
  case 8:
    psVar4 = *(short **)(puVar5 + 6);
    if (*(char *)(arg2 + 4) == '\0') {
      uVar10 = (uint)*psVar4;
    }
    else {
      uVar10 = (uint)CONCAT11((char)*psVar4,*(undefined1 *)((int)psVar4 + 1));
    }
    break;
  case 9:
    pbVar11 = *(byte **)(puVar5 + 6);
    if (*(char *)(arg2 + 4) != '\0') {
      uVar10 = (uint)(char)*pbVar11;
      goto LAB_000140b9;
    }
    uVar10 = (uint)(char)pbVar11[3];
LAB_00013f61:
    uVar10 = uVar10 << 0x18 | (uint)pbVar11[2] << 0x10 | (uint)*pbVar11 | (uint)pbVar11[1] << 8;
  }
  pvVar7 = NewIntegerObject(arg0,uVar10);
  return pvVar7;
}


