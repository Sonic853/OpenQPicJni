/* Ghidra pseudocode; not original source. RebuildExif */

/* ExifParser::RebuildExif() */

uchar ExifParser::RebuildExif(void *arg0)

{
  char cVar1;
  bool bVar2;
  uchar uVar3;
  void *pvVar4;
  int iVar5;
  ushort uVar6;
  uint uVar7;
  void *__src;
  int *piVar8;
  uchar *puVar9;
  undefined4 uVar10;
  int iVar11;
  uchar *puVar12;
  int iVar13;
  undefined4 *arg0_00;
  int local_50;
  uint local_4c;
  size_t local_44;
  uint local_34;
  uchar *local_30;
  uchar *local_2c;
  uchar auStack_28 [12];
  int local_1c [2];
  
  piVar8 = *(int **)(DAT_000131a4 + 0x12f10);
  arg0_00 = *(undefined4 **)((int)arg0 + 0x30);
  local_1c[0] = *piVar8;
  if (arg0_00 == (undefined4 *)0x0) {
    arg0_00 = operator_new(0x10);
    *arg0_00 = 0;
    arg0_00[1] = 0;
    arg0_00[2] = 0;
    arg0_00[3] = 0;
    pvVar4 = calloc(8,0x10);
    arg0_00[3] = pvVar4;
    if (pvVar4 != (void *)0x0) {
      arg0_00[1] = 8;
    }
  }
  FillIntEntry(arg0,0x112,3,*(uint *)((int)arg0 + 0x14),auStack_28);
  pvVar4 = ExifDirectory::AddLast(arg0_00);
  if (pvVar4 != (void *)0x0) {
    FUN_00012e98(arg0,pvVar4,auStack_28,auStack_28,local_1c);
    local_4c = arg0_00[2];
    iVar11 = 0;
    local_50 = ExifDirectory::CalcValueSize(arg0_00);
    do {
      pvVar4 = *(void **)((int)arg0 + iVar11 + 0x38);
      if ((pvVar4 != (void *)0x0) && (iVar13 = *(int *)((int)pvVar4 + 8), iVar13 != 0)) {
        local_4c = local_4c + 1;
        iVar5 = ExifDirectory::CalcValueSize(pvVar4);
        local_50 = local_50 + 2 + iVar13 * 0xc + iVar5;
      }
      iVar11 = iVar11 + 4;
    } while (iVar11 != 8);
    iVar11 = local_4c * 0xc;
    bVar2 = false;
    iVar13 = iVar11 + 6;
    local_44 = local_50 + 0x14 + iVar11;
    uVar7 = *(uint *)((int)arg0 + 0x28);
    if (((*(int *)((int)arg0 + 0x1c) != 0) && (iVar5 = *(int *)((int)arg0 + 0x20), iVar5 != 0)) &&
       (iVar5 + 0x1e + local_44 <= uVar7)) {
      local_44 = iVar5 + 0x32 + local_50 + iVar11;
      iVar13 = iVar11 + 0x24;
      bVar2 = true;
    }
    if (local_44 < uVar7) {
      local_44 = uVar7;
    }
    pvVar4 = calloc(local_44,1);
    if (pvVar4 != (void *)0x0) {
      memcpy(pvVar4,(void *)(DAT_000131a8 + 0x13010),6);
      puVar9 = (uchar *)((int)pvVar4 + 6);
      uVar10 = DAT_000131b0;
      if (*(char *)((int)arg0 + 4) != '\0') {
        uVar10 = DAT_000131ac;
      }
      *(char *)((int)pvVar4 + 7) = (char)uVar10;
      *(char *)((int)pvVar4 + 6) = (char)((uint)uVar10 >> 8);
      cVar1 = *(char *)((int)arg0 + 4);
      if (cVar1 == '\0') {
        *(undefined1 *)((int)pvVar4 + 8) = 0x2a;
        *(undefined1 *)((int)pvVar4 + 9) = 0;
      }
      else {
        *(undefined1 *)((int)pvVar4 + 8) = 0;
        *(undefined1 *)((int)pvVar4 + 9) = 0x2a;
      }
      local_34 = iVar13 + 8;
      FUN_00012b9a(cVar1,(int)pvVar4 + 10,8);
      local_30 = (uchar *)((int)pvVar4 + 0xe);
      FUN_00012b86(*(undefined1 *)((int)arg0 + 4),local_30,local_4c & 0xffff);
      iVar11 = arg0_00[2];
      local_30 = local_30 + 2;
      for (iVar13 = 0; iVar13 < iVar11; iVar13 = iVar13 + 1) {
        RebuildTag(arg0,(ExifTag *)(arg0_00[3] + iVar13 * 0x10),puVar9,&local_30,&local_34);
      }
      local_4c = 2;
      do {
        iVar11 = *(int *)((int)arg0 + local_4c * 4 + 0x30);
        if ((iVar11 != 0) && (uVar7 = *(uint *)(iVar11 + 8), uVar7 != 0)) {
          if (local_4c == 2) {
            uVar6 = (ushort)DAT_000131b4;
          }
          else {
            uVar6 = (ushort)DAT_000131b8;
          }
          FillIntEntry(arg0,uVar6,4,local_34,local_30);
          local_30 = local_30 + 0xc;
          local_2c = puVar9 + local_34;
          FUN_00012b86(*(undefined1 *)((int)arg0 + 4),local_2c,uVar7 & 0xffff);
          local_2c = local_2c + 2;
          iVar13 = *(int *)(iVar11 + 8);
          local_34 = local_34 + 2 + uVar7 * 0xc;
          for (iVar5 = 0; iVar5 < iVar13; iVar5 = iVar5 + 1) {
            RebuildTag(arg0,(ExifTag *)(*(int *)(iVar11 + 0xc) + iVar5 * 0x10),puVar9,&local_2c,
                       &local_34);
          }
        }
        local_4c = local_4c + 1;
      } while (local_4c != 4);
      if (bVar2) {
        FUN_00012b9a(*(undefined1 *)((int)arg0 + 4),local_30,local_34);
        local_30 = local_30 + 4;
        puVar12 = puVar9 + local_34;
        if (*(char *)((int)arg0 + 4) == '\0') {
          *puVar12 = '\x02';
          puVar12[1] = '\0';
        }
        else {
          *puVar12 = '\0';
          puVar12[1] = '\x02';
        }
        local_34 = local_34 + 0x1a;
        FillIntEntry(arg0,(ushort)DAT_000131bc,4,local_34,puVar12 + 2);
        FillIntEntry(arg0,(ushort)DAT_000131c0,4,*(uint *)((int)arg0 + 0x20),puVar12 + 0xe);
        uVar7 = local_34;
        __src = (void *)0x0;
        if (*(int *)((int)arg0 + 0x1c) != 0) {
          __src = (void *)(*(int *)((int)arg0 + 0x2c) + *(int *)((int)arg0 + 0x1c) + 6);
        }
        memcpy(puVar9 + local_34,__src,*(size_t *)((int)arg0 + 0x20));
        *(uint *)((int)arg0 + 0x1c) = uVar7;
        local_34 = *(int *)((int)arg0 + 0x20) + uVar7;
      }
      else {
        *(undefined4 *)((int)arg0 + 0x1c) = 0;
        *(undefined4 *)((int)arg0 + 0x20) = 0;
      }
      if (*(void **)((int)arg0 + 0x2c) != (void *)0x0) {
        free(*(void **)((int)arg0 + 0x2c));
      }
      *(void **)((int)arg0 + 0x2c) = pvVar4;
      uVar3 = '\x01';
      *(size_t *)((int)arg0 + 0x28) = local_44;
      goto LAB_0001317e;
    }
  }
  uVar3 = '\0';
LAB_0001317e:
  if (local_1c[0] == *piVar8) {
    return uVar3;
  }
                    /* WARNING: Subroutine does not return */
  __stack_chk_fail();
}


