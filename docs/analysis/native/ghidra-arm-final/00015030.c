/* Ghidra pseudocode; not original source. FindNextFrame */

/* GifImage::FindNextFrame() */

uchar GifImage::FindNextFrame(void *arg0)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  void *pvVar4;
  uint uVar5;
  int iVar6;
  int iVar7;
  bool bVar8;
  undefined2 local_68;
  undefined2 local_66;
  undefined2 local_64;
  undefined2 local_62;
  int local_60;
  uint local_5c;
  uint local_58;
  uint local_54;
  int local_50;
  void *local_4c;
  int local_48;
  int local_44;
  undefined1 auStack_40 [44];
  
  memset(&local_68,0,0x28);
  local_60 = 100;
  local_58 = 0xffffffff;
  bVar1 = false;
  do {
    iVar2 = GetNextBlock(arg0);
    iVar3 = GetNextBlockLen(arg0);
    if ((iVar3 < 1) || (uVar5 = *(uint *)((int)arg0 + 8), *(uint *)((int)arg0 + 4) <= uVar5)) {
      return '\0';
    }
    if (iVar2 == 3) {
      iVar2 = *(int *)arg0 + uVar5;
      if (*(ushort *)(iVar2 + 4) < 2) {
        local_60 = 100;
      }
      else {
        local_60 = (uint)*(ushort *)(iVar2 + 4) * 10;
      }
      local_5c = (*(byte *)(iVar2 + 3) & 0x1f) >> 2;
      if ((int)((uint)*(byte *)(iVar2 + 3) << 0x1f) < 0) {
        local_58 = (uint)*(byte *)(iVar2 + 6);
      }
      else {
        local_58 = 0xffffffff;
      }
    }
    else if (iVar2 == 5) {
      iVar2 = *(int *)arg0 + uVar5;
      local_68 = *(undefined2 *)(iVar2 + 1);
      local_66 = *(undefined2 *)(iVar2 + 3);
      local_64 = *(undefined2 *)(iVar2 + 5);
      local_62 = *(undefined2 *)(iVar2 + 7);
      if ((int)(uint)*(byte *)(iVar2 + 9) >> 7 == 1) {
        local_50 = 1 << (*(byte *)(iVar2 + 9) & 7) + 1;
        local_4c = BuildColorTable(arg0,(void *)(iVar2 + 10),local_50);
        if (local_4c == (void *)0x0) {
          return '\0';
        }
      }
      else {
        local_50 = 0;
        local_4c = (void *)0x0;
      }
      local_54 = (*(byte *)(iVar2 + 9) & 0x7f) >> 6;
      local_48 = iVar2 + local_50 * 3 + 10;
      uVar5 = *(int *)arg0 + *(int *)((int)arg0 + 4);
      if (uVar5 < (uint)(local_48 + iVar3)) {
        iVar3 = uVar5 - local_48;
      }
      if (iVar3 < 1) {
        return '\0';
      }
      iVar2 = *(int *)((int)arg0 + 0x14) + local_60;
      *(char *)((int)arg0 + 0x14) = (char)iVar2;
      *(char *)((int)arg0 + 0x15) = (char)((uint)iVar2 >> 8);
      *(char *)((int)arg0 + 0x17) = (char)((uint)iVar2 >> 0x18);
      *(char *)((int)arg0 + 0x16) = (char)((uint)iVar2 >> 0x10);
      local_44 = iVar3;
      memcpy(auStack_40,&local_68,0x28);
      iVar3 = *(int *)((int)arg0 + 0x2d);
      iVar2 = *(int *)((int)arg0 + 0x31) + 1;
      if (iVar3 < iVar2) {
        iVar6 = *(int *)((int)arg0 + 0x29);
        if (*(int *)((int)arg0 + 0x29) < 1) {
          if (iVar3 < 0x100) {
            iVar6 = 0x100;
          }
          else {
            iVar6 = iVar3;
            if (0x2000 < iVar3) {
              iVar6 = 0x2000;
            }
          }
        }
        iVar7 = iVar3 + iVar6;
        if (iVar3 + iVar6 < iVar2) {
          iVar7 = iVar2;
        }
        pvVar4 = realloc(*(void **)((int)arg0 + 0x35),iVar7 * 0x28);
        *(void **)((int)arg0 + 0x35) = pvVar4;
        if (pvVar4 != (void *)0x0) {
          *(int *)((int)arg0 + 0x2d) = iVar7;
          goto LAB_00015216;
        }
        *(undefined4 *)((int)arg0 + 0x2d) = 0;
        *(undefined4 *)((int)arg0 + 0x31) = 0;
      }
      else {
LAB_00015216:
        iVar2 = *(int *)((int)arg0 + 0x31);
        *(int *)((int)arg0 + 0x31) = iVar2 + 1;
        memcpy((void *)(*(int *)((int)arg0 + 0x35) + iVar2 * 0x28),auStack_40,0x28);
      }
      bVar1 = true;
    }
    iVar2 = GetNextBlockLen(arg0);
    if (iVar2 < 1) {
      bVar8 = false;
    }
    else {
      uVar5 = iVar2 + *(int *)((int)arg0 + 8);
      *(char *)((int)arg0 + 9) = (char)(uVar5 >> 8);
      *(char *)((int)arg0 + 10) = (char)(uVar5 >> 0x10);
      *(char *)((int)arg0 + 0xb) = (char)(uVar5 >> 0x18);
      *(char *)((int)arg0 + 8) = (char)uVar5;
      bVar8 = uVar5 < CONCAT13(*(undefined1 *)((int)arg0 + 7),
                               CONCAT12(*(undefined1 *)((int)arg0 + 6),
                                        *(undefined2 *)((int)arg0 + 4)));
    }
    if ((bVar1) && (bVar8)) {
      return '\x01';
    }
  } while( true );
}


