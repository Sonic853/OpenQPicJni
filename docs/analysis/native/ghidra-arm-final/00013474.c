/* Ghidra pseudocode; not original source. ParseExifOrXmp */

/* ExifParser::ParseExifOrXmp(int, int, unsigned int) */

uchar ExifParser::ParseExifOrXmp(void *arg0,int arg1,int arg2,int arg3)

{
  bool bVar1;
  uchar uVar2;
  void *__buf;
  size_t sVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  undefined1 uVar8;
  uint uVar9;
  char *pcVar10;
  char *pcVar11;
  size_t sVar12;
  bool bVar13;
  
  if (arg2 < 0xe) {
    return '\0';
  }
  __buf = malloc(arg2);
  if (__buf == (void *)0x0) {
    return '\0';
  }
  sVar12 = arg2;
  if (0x20 < arg2) {
    sVar12 = 0x20;
  }
  sVar3 = read(arg1,__buf,sVar12);
  iVar5 = DAT_000135e8;
  if (sVar3 == sVar12) {
    iVar4 = FUN_00012b3c(__buf,sVar12,DAT_000135e8 + 0x134d0,6);
    if (iVar4 == 0) {
      bVar13 = *(int *)((int)arg0 + 0x24) == 0;
      bVar1 = false;
    }
    else {
      if (((int)sVar12 < 0x1d) ||
         (iVar5 = FUN_00012b3c(__buf,sVar12,iVar5 + 0x134d7,0x1d), iVar5 != 0)) goto LAB_000135d2;
      bVar1 = true;
      bVar13 = false;
    }
    sVar3 = arg2 - sVar3;
    if (((int)sVar3 < 1) ||
       (sVar12 = read(arg1,(void *)((int)__buf + sVar12),sVar3), sVar12 == sVar3)) {
      if (bVar13) {
        uVar9 = (uint)CONCAT11(*(undefined1 *)((int)__buf + 6),*(undefined1 *)((int)__buf + 7));
        if (uVar9 == DAT_000135ec) {
          uVar8 = 1;
        }
        else {
          if (uVar9 != DAT_000135f0) goto LAB_000135d2;
          uVar8 = 0;
        }
        *(undefined1 *)((int)arg0 + 4) = uVar8;
        iVar5 = FUN_00012b70(*(undefined1 *)((int)arg0 + 4),(int)__buf + 8);
        if (iVar5 == 0x2a) {
          iVar5 = Get32U(arg0,(void *)((int)__buf + 10));
          uVar2 = ParseIFD(arg0,(void *)((int)__buf + 6 + iVar5),(void *)((int)__buf + 6),
                           (void *)((int)__buf + arg2),0,0);
          if (uVar2 != '\0') {
            uVar9 = 0;
            if ((*(int *)((int)arg0 + 0x1c) == 0) ||
               (uVar9 = (arg2 - *(int *)((int)arg0 + 0x1c)) - 6, uVar9 = uVar9 & (int)~uVar9 >> 0x1f
               , uVar9 < *(uint *)((int)arg0 + 0x20))) {
              *(uint *)((int)arg0 + 0x20) = uVar9;
            }
            *(void **)((int)arg0 + 0x2c) = __buf;
            *(int *)((int)arg0 + 0x28) = arg2;
            *(int *)((int)arg0 + 0x24) = arg3;
            return uVar2;
          }
        }
      }
      else if (bVar1) {
        if ((*(char *)((int)arg0 + 5) == '\0') && (0x1d < arg2)) {
          pcVar10 = (char *)((int)__buf + 0x1d);
          pcVar6 = (char *)(DAT_000135f4 + 0x13598);
          for (pcVar11 = pcVar10; pcVar11 < (char *)((int)__buf + arg2); pcVar11 = pcVar11 + 1) {
            pcVar7 = (char *)(DAT_000135f8 + 0x1359a);
            if (*pcVar11 == *pcVar6) {
              if (pcVar6 == (char *)(DAT_000135fc + 0x1359c)) {
                pcVar10 = pcVar11;
              }
              pcVar7 = pcVar6 + 1;
            }
            if (*pcVar7 == '\0') goto LAB_000135c2;
            pcVar6 = pcVar7;
          }
          pcVar10 = (char *)0x0;
LAB_000135c2:
          *(char *)((int)arg0 + 5) = '\x01' - (pcVar10 == (char *)0x0);
        }
        free(__buf);
        return '\x01';
      }
    }
  }
LAB_000135d2:
  free(__buf);
  return '\0';
}


