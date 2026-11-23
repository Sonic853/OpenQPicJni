/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifGet3RealValue */

void * Java_com_alensw_jni_JniUtils_exifGet3RealValue
                 (void **arg0,void *arg1,int arg2,int arg3,uchar arg4)

{
  double *pdVar1;
  ushort uVar2;
  int iVar3;
  double *pdVar4;
  void *pvVar5;
  int iVar6;
  ushort *puVar7;
  uint uVar8;
  uint uVar9;
  double *pdVar10;
  bool bVar11;
  uint local_40;
  double local_34;
  double local_2c;
  double local_24;
  
  if (arg2 == 0) {
    return (void *)0x0;
  }
  iVar3 = *(int *)(arg2 + 0x30 + ((int)((uint)(arg4 != '\0') << 0x1f) >> 0x1f & 3U) * 4);
  if ((iVar3 == 0) || (*(int *)(iVar3 + 8) < 1)) {
    bVar11 = true;
    puVar7 = (ushort *)0x0;
LAB_000141a8:
    if ((bool)(arg4 == '\0' & bVar11)) {
      iVar3 = *(int *)(arg2 + 0x38);
      bVar11 = true;
      if ((iVar3 == 0) || (*(int *)(iVar3 + 8) < 1)) {
        puVar7 = (ushort *)0x0;
      }
      else {
        puVar7 = *(ushort **)(iVar3 + 0xc);
        if (arg3 == (uint)*puVar7) goto LAB_00014268;
        iVar6 = 0;
        do {
          puVar7 = puVar7 + 8;
          iVar6 = iVar6 + 1;
          if (iVar6 == *(int *)(iVar3 + 8)) {
            puVar7 = (ushort *)0x0;
            goto LAB_00014210;
          }
        } while (arg3 != (uint)*puVar7);
        bVar11 = puVar7 == (ushort *)0x0;
      }
    }
LAB_00014210:
    if ((bVar11) && (0x7fff < arg3)) {
      iVar3 = *(int *)(arg2 + 0x34);
      if (iVar3 == 0) {
        return (void *)0x0;
      }
      if (*(int *)(iVar3 + 8) < 1) {
        return (void *)0x0;
      }
      puVar7 = *(ushort **)(iVar3 + 0xc);
      if (arg3 != (uint)*puVar7) {
        iVar6 = 0;
        do {
          puVar7 = puVar7 + 8;
          iVar6 = iVar6 + 1;
          if (iVar6 == *(int *)(iVar3 + 8)) {
            return (void *)0x0;
          }
        } while (arg3 != (uint)*puVar7);
      }
    }
  }
  else {
    puVar7 = *(ushort **)(iVar3 + 0xc);
    if (arg3 != (uint)*puVar7) {
      iVar6 = 0;
      do {
        puVar7 = puVar7 + 8;
        iVar6 = iVar6 + 1;
        if (iVar6 == *(int *)(iVar3 + 8)) {
          bVar11 = true;
          puVar7 = (ushort *)0x0;
          goto LAB_000141a8;
        }
      } while (arg3 != (uint)*puVar7);
      bVar11 = puVar7 == (ushort *)0x0;
      goto LAB_000141a8;
    }
  }
LAB_00014268:
  if (puVar7 == (ushort *)0x0) {
    return (void *)0x0;
  }
  pdVar4 = *(double **)(puVar7 + 6);
  pdVar1 = pdVar4 + 3;
  pdVar10 = (double *)(*(int *)(puVar7 + 4) + (int)pdVar4);
  if (pdVar10 < pdVar1) {
    return (void *)0x0;
  }
  uVar2 = puVar7[1];
  if (uVar2 == 10) {
LAB_0001452a:
    if (pdVar10 < pdVar4 + 1) {
LAB_000143e0:
      local_34 = 0.0;
    }
    else {
      if (*(char *)(arg2 + 4) == '\0') {
        local_40 = (int)*(char *)((int)pdVar4 + 3) << 0x18 |
                   (uint)*(byte *)((int)pdVar4 + 2) << 0x10 | (uint)*(byte *)pdVar4 |
                   (uint)*(byte *)((int)pdVar4 + 1) << 8;
        uVar9 = (int)*(char *)((int)pdVar4 + 7) << 0x18 | (uint)*(byte *)((int)pdVar4 + 6) << 0x10 |
                (uint)*(byte *)((int)pdVar4 + 4) | (uint)*(byte *)((int)pdVar4 + 5) << 8;
      }
      else {
        local_40 = (int)*(char *)pdVar4 << 0x18 | (uint)*(byte *)((int)pdVar4 + 1) << 0x10 |
                   (uint)*(byte *)((int)pdVar4 + 3) | (uint)*(byte *)((int)pdVar4 + 2) << 8;
        uVar9 = (int)*(char *)((int)pdVar4 + 4) << 0x18 | (uint)*(byte *)((int)pdVar4 + 5) << 0x10 |
                (uint)*(byte *)((int)pdVar4 + 7) | (uint)*(byte *)((int)pdVar4 + 6) << 8;
      }
      if (uVar9 == 0) goto LAB_000143e0;
      local_34 = (double)(int)local_40 / (double)(int)uVar9;
    }
    if (uVar2 == 10) {
LAB_00014400:
      if (pdVar10 < pdVar4 + 2) goto LAB_0001448b;
      if (*(char *)(arg2 + 4) == '\0') {
        local_40 = (int)*(char *)((int)pdVar4 + 0xb) << 0x18 |
                   (uint)*(byte *)((int)pdVar4 + 10) << 0x10 | (uint)*(byte *)(pdVar4 + 1) |
                   (uint)*(byte *)((int)pdVar4 + 9) << 8;
        uVar9 = (int)*(char *)((int)pdVar4 + 0xf) << 0x18 |
                (uint)*(byte *)((int)pdVar4 + 0xe) << 0x10 | (uint)*(byte *)((int)pdVar4 + 0xc) |
                (uint)*(byte *)((int)pdVar4 + 0xd) << 8;
      }
      else {
        local_40 = (int)*(char *)(pdVar4 + 1) << 0x18 | (uint)*(byte *)((int)pdVar4 + 9) << 0x10 |
                   (uint)*(byte *)((int)pdVar4 + 0xb) | (uint)*(byte *)((int)pdVar4 + 10) << 8;
        uVar9 = (int)*(char *)((int)pdVar4 + 0xc) << 0x18 |
                (uint)*(byte *)((int)pdVar4 + 0xd) << 0x10 | (uint)*(byte *)((int)pdVar4 + 0xf) |
                (uint)*(byte *)((int)pdVar4 + 0xe) << 8;
      }
      if (uVar9 == 0) goto LAB_0001448b;
      local_2c = (double)(int)local_40 / (double)(int)uVar9;
    }
    else {
      if (uVar2 < 0xb) {
        if (uVar2 == 5) goto LAB_00014400;
      }
      else {
        if (uVar2 == 0xb) goto LAB_00014361;
        if (uVar2 == 0xc) goto LAB_000142bb;
      }
LAB_0001448b:
      local_2c = 0.0;
    }
    if (uVar2 == 10) {
LAB_000144ab:
      if (pdVar1 <= pdVar10) {
        if (*(char *)(arg2 + 4) == '\0') {
          uVar8 = (int)*(char *)((int)pdVar4 + 0x13) << 0x18 |
                  (uint)*(byte *)((int)pdVar4 + 0x12) << 0x10 | (uint)*(byte *)(pdVar4 + 2) |
                  (uint)*(byte *)((int)pdVar4 + 0x11) << 8;
          uVar9 = (int)*(char *)((int)pdVar4 + 0x17) << 0x18 |
                  (uint)*(byte *)((int)pdVar4 + 0x16) << 0x10 | (uint)*(byte *)((int)pdVar4 + 0x14)
                  | (uint)*(byte *)((int)pdVar4 + 0x15) << 8;
        }
        else {
          uVar8 = (int)*(char *)(pdVar4 + 2) << 0x18 | (uint)*(byte *)((int)pdVar4 + 0x11) << 0x10 |
                  (uint)*(byte *)((int)pdVar4 + 0x13) | (uint)*(byte *)((int)pdVar4 + 0x12) << 8;
          uVar9 = (int)*(char *)((int)pdVar4 + 0x14) << 0x18 |
                  (uint)*(byte *)((int)pdVar4 + 0x15) << 0x10 | (uint)*(byte *)((int)pdVar4 + 0x17)
                  | (uint)*(byte *)((int)pdVar4 + 0x16) << 8;
        }
        if (uVar9 != 0) {
          local_24 = (double)(int)uVar8 / (double)(int)uVar9;
          goto LAB_000142e0;
        }
      }
    }
    else if (uVar2 < 0xb) {
      if (uVar2 == 5) goto LAB_000144ab;
    }
    else {
      if (uVar2 == 0xb) goto LAB_0001437b;
      if (uVar2 == 0xc) goto LAB_000142d1;
    }
  }
  else {
    if (uVar2 < 0xb) {
      if (uVar2 == 5) goto LAB_0001452a;
      goto LAB_000143e0;
    }
    if (uVar2 == 0xb) {
      local_34 = 0.0;
      if ((double *)((int)pdVar4 + 4U) <= pdVar10) {
        local_34 = (double)*(float *)pdVar4;
      }
LAB_00014361:
      local_2c = 0.0;
      if ((double *)((int)pdVar4 + 0xcU) <= pdVar10) {
        local_2c = (double)*(float *)(pdVar4 + 1);
      }
LAB_0001437b:
      if ((double *)((int)pdVar4 + 0x14U) <= pdVar10) {
        local_24 = (double)*(float *)(pdVar4 + 2);
        goto LAB_000142e0;
      }
    }
    else {
      if (uVar2 != 0xc) goto LAB_000143e0;
      local_34 = 0.0;
      if (pdVar4 + 1 <= pdVar10) {
        local_34 = *pdVar4;
      }
LAB_000142bb:
      local_2c = 0.0;
      if (pdVar4 + 2 <= pdVar10) {
        local_2c = pdVar4[1];
      }
LAB_000142d1:
      if (pdVar1 <= pdVar10) {
        local_24 = pdVar4[2];
        goto LAB_000142e0;
      }
    }
  }
  local_24 = 0.0;
LAB_000142e0:
  pvVar5 = (void *)(**(code **)((int)*arg0 + 0x2d8))(arg0,3);
  if (pvVar5 == (void *)0x0) {
    return (void *)0x0;
  }
  (**(code **)((int)*arg0 + 0x358))(arg0,pvVar5,0,3,&local_34);
  return pvVar5;
}


