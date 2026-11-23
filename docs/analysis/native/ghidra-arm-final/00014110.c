/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fsScanPictures */

int Java_com_alensw_jni_JniUtils_fsScanPictures(void **arg0,void *arg1,int arg2,void *arg3,int arg4)

{
  uint uVar1;
  char *pcVar2;
  uchar uVar3;
  int iVar4;
  int iVar5;
  DIR *__dirp;
  dirent *pdVar6;
  size_t sVar7;
  int extraout_r1;
  uint uVar8;
  byte *pbVar9;
  char *pcVar10;
  uint uVar11;
  byte *pbVar12;
  uint uVar13;
  char *pcVar14;
  uchar *puVar15;
  byte bVar16;
  bool bVar17;
  byte *pbVar18;
  char *__s;
  int local_c8;
  int local_b8;
  int local_b4;
  int local_ac;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  byte *local_84;
  stat sStack_80;
  
  if (arg2 == 0) {
    return -1;
  }
  local_8c = 0;
  local_88 = 0;
  local_84 = (byte *)0x0;
  local_90 = 0;
  iVar4 = GetFolderPath(arg0,arg3,(StringT<char> *)&local_90);
  if (iVar4 == 0) {
LAB_0001413c:
    local_b4 = 2;
  }
  else if (arg4 << 0x1c < 0) {
    iVar5 = StringT<char>::Add((StringT<char> *)&local_90,(char *)(DAT_0001441c + 0x1414e),-1);
    if (iVar5 == 0) goto LAB_0001413c;
    iVar5 = access((char *)local_84,0);
    local_b4 = 3;
    if (iVar5 != 0) {
      StringT<char>::SetLength((StringT<char> *)&local_90,iVar4);
      goto LAB_0001416e;
    }
  }
  else {
LAB_0001416e:
    iVar5 = iVar4;
    if (**(int **)(DAT_00014420 + 0x14178) < iVar4) {
      iVar5 = **(int **)(DAT_00014420 + 0x14178);
    }
    pbVar9 = *(byte **)(DAT_00014424 + 0x14188);
    pbVar18 = pbVar9 + iVar5;
    for (pbVar12 = local_84; (pbVar9 < pbVar18 && (pbVar12 < local_84 + iVar5));
        pbVar12 = pbVar12 + 1) {
      local_ac = (uint)*pbVar9 - (uint)*pbVar12;
      if ((local_ac != 0) || (*pbVar12 == 0)) goto LAB_000141ac;
      pbVar9 = pbVar9 + 1;
    }
    local_ac = 0;
LAB_000141ac:
    uVar13 = arg4 & 1;
    uVar1 = (uint)((arg4 & 0xf0U) != 0);
    __dirp = opendir((char *)local_84);
    if (__dirp == (DIR *)0x0) {
      local_b4 = 4;
    }
    else {
      local_b4 = 0;
      local_b8 = 0;
LAB_000141d6:
      do {
        do {
          pdVar6 = readdir(__dirp);
          if (pdVar6 == (dirent *)0x0) {
            bVar17 = false;
            goto LAB_000143d8;
          }
          if (uVar13 != 0) {
            local_b8 = local_b8 + 1;
            __aeabi_idivmod(local_b8,300);
            if ((extraout_r1 == 0) && (*(char *)arg2 != '\0')) goto LAB_000143d6;
          }
          __s = pdVar6->d_name + 8;
        } while ((pdVar6->d_name[8] == '.') &&
                ((((arg4 & 2U) == 0 || (pdVar6->d_name[9] == '\0')) ||
                 ((pdVar6->d_name[9] == '.' && (pdVar6->d_name[10] == '\0'))))));
        sVar7 = strlen(__s);
        bVar16 = pdVar6->d_name[7];
        if ((local_ac != 0) && (bVar16 == 0)) {
          StringT<char>::SetLength((StringT<char> *)&local_90,iVar4);
          iVar5 = StringT<char>::Add((StringT<char> *)&local_90,__s,sVar7);
          if (iVar5 == 0) break;
          iVar5 = stat((char *)local_84,&sStack_80);
          if (iVar5 == 0) {
            if ((sStack_80.st_mode & 0xf000) == 0x8000) {
              bVar16 = 8;
            }
            else if ((sStack_80.st_mode & 0xf000) == 0x4000) {
              bVar17 = true;
              goto LAB_00014284;
            }
          }
          bVar17 = true;
LAB_000142f6:
          if ((bVar16 & 0xf7) == 0) {
            pcVar10 = __s + sVar7;
            pcVar14 = pcVar10;
            do {
              pcVar2 = pcVar14;
              pcVar14 = pcVar2 + -1;
              if (pcVar14 < __s) goto LAB_000141d6;
            } while (*pcVar14 != '.');
            if ((pcVar14 < pcVar10) && (pcVar10 + -5 <= pcVar14)) {
              local_c8 = (int)pcVar10 - (int)pcVar2;
              if (4 < local_c8) {
                local_c8 = 4;
              }
              uVar8 = 0;
              for (uVar11 = 0; (int)uVar11 < local_c8; uVar11 = uVar11 + 1) {
                uVar8 = uVar8 | ((byte)pcVar14[uVar11 + 1] | 0x20) << ((uVar11 & 0x1f) << 3);
              }
              puVar15 = (uchar *)(arg2 + (uVar8 >> 0x18) * 4);
              do {
                puVar15 = *(uchar **)(puVar15 + 8);
                if (puVar15 == (uchar *)0x0) goto LAB_000141d6;
              } while (*(uint *)(puVar15 + 4) != uVar8);
              uVar3 = *puVar15;
              if (uVar3 != '\0') {
                if (uVar1 == 0) {
                  sStack_80.st_blksize = 0;
                  sStack_80.st_blocks = 0;
                  sStack_80.__unused4 = uVar1;
                }
                else if ((!bVar17) && (bVar16 == 8)) {
                  StringT<char>::SetLength((StringT<char> *)&local_90,iVar4);
                  iVar5 = StringT<char>::Add((StringT<char> *)&local_90,__s,sVar7);
                  if (iVar5 == 0) break;
                  iVar5 = stat((char *)local_84,&sStack_80);
                  if (iVar5 != 0) {
                    sStack_80.st_blksize = 0;
                    sStack_80.st_blocks = 0;
                    sStack_80.__unused4 = 0;
                  }
                }
                uVar3 = FileScanner::AddToFolder((void *)arg2,arg0,arg3,__s,uVar3,&sStack_80);
                if (uVar3 == '\0') break;
                local_b4 = local_b4 + 1;
              }
            }
          }
          goto LAB_000141d6;
        }
        bVar17 = false;
        if (bVar16 != 4) goto LAB_000142f6;
LAB_00014284:
        if (uVar13 == 0) goto LAB_000141d6;
        if (uVar1 == 0) {
          sStack_80.st_blksize = 0;
          sStack_80.st_blocks = 0;
          sStack_80.__unused4 = uVar1;
        }
        else if (!bVar17) {
          StringT<char>::SetLength((StringT<char> *)&local_90,iVar4);
          iVar5 = StringT<char>::Add((StringT<char> *)&local_90,__s,-1);
          if (iVar5 == 0) break;
          iVar5 = stat((char *)local_84,&sStack_80);
          if (iVar5 != 0) {
            sStack_80.st_blksize = 0;
            sStack_80.st_blocks = 0;
            sStack_80.__unused4 = 0;
          }
        }
        uVar3 = FileScanner::AddToFolder((void *)arg2,arg0,arg3,__s,'D',&sStack_80);
      } while (uVar3 != '\0');
LAB_000143d6:
      bVar17 = true;
LAB_000143d8:
      closedir(__dirp);
      if (bVar17) {
        local_b4 = 5;
      }
      else {
        if ((local_b4 != 0) || ((uVar13 != 0 && (local_b4 = 0, 1 < local_b8)))) goto LAB_00014404;
        local_b4 = 6;
      }
    }
  }
  local_b4 = -local_b4;
LAB_00014404:
  if (local_84 != (byte *)0x0) {
    free(local_84);
  }
  return local_b4;
}


