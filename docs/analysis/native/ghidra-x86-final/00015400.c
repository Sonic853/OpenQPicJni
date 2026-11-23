/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fsScanPictures */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

int Java_com_alensw_jni_JniUtils_fsScanPictures(void **arg0,void *arg1,int arg2,void *arg3,int arg4)

{
  char *pcVar1;
  bool bVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  char *pcVar6;
  DIR *__dirp;
  dirent *pdVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  size_t sVar11;
  char *pcVar12;
  size_t __size;
  size_t sVar13;
  size_t sVar14;
  byte bVar15;
  char *pcVar16;
  bool bVar17;
  bool bVar18;
  int local_c0;
  size_t local_b8;
  uint local_a4;
  int local_9c;
  size_t local_8c;
  size_t local_88;
  int local_84;
  char *local_80;
  stat local_7c;
  undefined4 uStack_14;
  
  uStack_14 = 0x15409;
  if (arg2 == 0) {
    return -1;
  }
  local_8c = 0;
  local_88 = 0;
  local_84 = 0;
  local_80 = (char *)0x0;
  iVar5 = GetFolderPath(arg0,arg3,&local_8c);
  if (iVar5 == 0) {
    local_9c = -2;
  }
  else {
    if ((arg4 & 8U) != 0) {
      sVar14 = 0;
      do {
        sVar11 = sVar14;
        sVar14 = sVar11 + 1;
      } while (".nomedia"[sVar11 + 1] != '\0');
      sVar11 = sVar11 + 2 + local_84;
      if ((int)local_88 < (int)sVar11) {
        sVar13 = local_8c;
        if ((((int)local_8c < 1) && (sVar13 = 0x100, 0xff < (int)local_88)) &&
           (sVar13 = 0x2000, (int)local_88 < 0x2001)) {
          sVar13 = local_88;
        }
        if ((int)sVar11 <= (int)(local_88 + sVar13)) {
          sVar11 = local_88 + sVar13;
        }
        local_80 = realloc(local_80,sVar11);
        local_88 = sVar11;
        if (local_80 == (char *)0x0) {
          return -2;
        }
      }
      memcpy(local_80 + local_84,".nomedia",sVar14);
      local_84 = sVar14 + local_84;
      local_80[local_84] = '\0';
      iVar8 = access(local_80,0);
      if (iVar8 == 0) {
        local_9c = -3;
        goto LAB_00015811;
      }
      if (iVar5 < local_84) {
        local_80[iVar5] = '\0';
        local_84 = iVar5;
      }
    }
    iVar8 = *(int *)PTR_g_cchSDPath_0001af50;
    if (iVar5 <= *(int *)PTR_g_cchSDPath_0001af50) {
      iVar8 = iVar5;
    }
    pcVar1 = PTR_g_szSDPath_0001af54 + iVar8;
    pcVar16 = local_80 + iVar8;
    bVar17 = PTR_g_szSDPath_0001af54 < pcVar1 && local_80 < pcVar16;
    if (PTR_g_szSDPath_0001af54 < pcVar1 && local_80 < pcVar16) {
      bVar17 = *PTR_g_szSDPath_0001af54 != *local_80;
      if ((!bVar17) && (pcVar6 = local_80, pcVar12 = PTR_g_szSDPath_0001af54, *local_80 != '\0')) {
        while( true ) {
          pcVar6 = pcVar6 + 1;
          pcVar12 = pcVar12 + 1;
          if ((pcVar16 <= pcVar6) || (pcVar1 <= pcVar12)) break;
          bVar17 = *pcVar12 != *pcVar6;
          if ((bVar17) || (*pcVar6 == '\0')) goto LAB_00015500;
        }
        bVar17 = false;
      }
    }
LAB_00015500:
    bVar18 = (arg4 & 0xf0U) == 0;
    __dirp = opendir(local_80);
    if (__dirp == (DIR *)0x0) {
      local_9c = -4;
    }
    else {
      local_9c = 0;
      local_c0 = 0;
LAB_00015560:
      pdVar7 = readdir(__dirp);
      if (pdVar7 != (dirent *)0x0) {
        if ((((arg4 & 1U) == 0) || (local_c0 = local_c0 + 1, local_c0 != (local_c0 / 300) * 300)) ||
           (*(char *)arg2 == '\0')) goto LAB_000155b5;
        goto LAB_00015961;
      }
      closedir(__dirp);
      if ((local_9c == 0) && ((local_c0 < 2 || (local_9c = 0, (arg4 & 1U) == 0)))) {
        local_9c = -6;
      }
    }
  }
LAB_00015811:
  if (local_80 != (char *)0x0) {
    free(local_80);
  }
  return local_9c;
LAB_000155b5:
  pcVar1 = pdVar7->d_name + 8;
  if ((pdVar7->d_name[8] == '.') &&
     ((((arg4 & 2U) == 0 || (pdVar7->d_name[9] == '\0')) ||
      ((pdVar7->d_name[9] == '.' && (pdVar7->d_name[10] == '\0')))))) goto LAB_00015560;
  local_b8 = strlen(pcVar1);
  bVar15 = pdVar7->d_name[7];
  if ((bVar17) && (bVar15 == 0)) {
    if (iVar5 < local_84) {
      local_80[iVar5] = '\0';
      local_84 = iVar5;
    }
    if (local_b8 == 0xffffffff) {
      if (pdVar7->d_name[8] != '\0') {
        sVar14 = 0;
        do {
          sVar11 = sVar14;
          sVar14 = sVar11 + 1;
        } while (pdVar7->d_name[sVar11 + 9] != '\0');
        sVar11 = sVar11 + 2 + local_84;
        if ((int)local_88 < (int)sVar11) goto LAB_00015a0a;
        goto LAB_00015a49;
      }
LAB_00015618:
      iVar8 = stat(local_80,&local_7c);
      if (iVar8 == 0) {
        if ((local_7c.st_mode & 0xf000) != 0x8000) {
          if ((local_7c.st_mode & 0xf000) == 0x4000) {
            bVar2 = true;
            goto LAB_00015840;
          }
          goto LAB_00015652;
        }
        bVar15 = 8;
      }
      else {
LAB_00015652:
        bVar15 = 0;
      }
      bVar2 = true;
      goto LAB_00015659;
    }
    if (local_b8 == 0) goto LAB_00015618;
    sVar11 = local_b8 + 1 + local_84;
    sVar14 = local_b8;
    if ((int)sVar11 <= (int)local_88) {
LAB_00015a49:
      memcpy(local_80 + local_84,pcVar1,sVar14);
      local_84 = sVar14 + local_84;
      local_80[local_84] = '\0';
      goto LAB_00015618;
    }
LAB_00015a0a:
    sVar13 = local_8c;
    if ((((int)local_8c < 1) && (sVar13 = 0x100, 0xff < (int)local_88)) &&
       (sVar13 = 0x2000, (int)local_88 < 0x2001)) {
      sVar13 = local_88;
    }
    __size = sVar13 + local_88;
    if ((int)(sVar13 + local_88) < (int)sVar11) {
      __size = sVar11;
    }
    local_80 = realloc(local_80,__size);
    local_88 = __size;
    if (local_80 != (char *)0x0) goto LAB_00015a49;
LAB_00015cb5:
    local_88 = 0;
    local_84 = 0;
    goto LAB_00015961;
  }
  bVar2 = false;
  if (bVar15 == 4) {
LAB_00015840:
    if ((arg4 & 1U) == 0) goto LAB_00015560;
    if (bVar18) {
LAB_00015a90:
      local_7c.st_ctim.tv_sec = 0;
      local_7c.st_size = 0;
      local_7c.st_blksize = 0;
    }
    else if (!bVar2) {
      if (iVar5 < local_84) {
        local_80[iVar5] = '\0';
        local_84 = iVar5;
      }
      if (pdVar7->d_name[8] != '\0') {
        sVar14 = 0;
        do {
          sVar11 = sVar14;
          sVar14 = sVar11 + 1;
        } while (pdVar7->d_name[sVar11 + 9] != '\0');
        sVar11 = sVar11 + 2 + local_84;
        if ((int)local_88 < (int)sVar11) {
          sVar13 = local_8c;
          if ((((int)local_8c < 1) && (sVar13 = 0x100, 0xff < (int)local_88)) &&
             (sVar13 = 0x2000, (int)local_88 < 0x2001)) {
            sVar13 = local_88;
          }
          if ((int)sVar11 <= (int)(local_88 + sVar13)) {
            sVar11 = local_88 + sVar13;
          }
          local_80 = realloc(local_80,sVar11);
          local_88 = sVar11;
          if (local_80 == (char *)0x0) goto LAB_00015cb5;
        }
        memcpy(local_80 + local_84,pcVar1,sVar14);
        local_84 = sVar14 + local_84;
        local_80[local_84] = '\0';
      }
      iVar8 = stat(local_80,&local_7c);
      if (iVar8 != 0) goto LAB_00015a90;
    }
    iVar8 = (**(code **)((int)*arg0 + 0x29c))(arg0,pcVar1);
    if (iVar8 != 0) {
      _JNIEnv::CallVoidMethod
                (arg0,arg3,*(void **)(arg2 + 4),0x44,local_7c.st_ctim.tv_sec,local_7c.st_size,
                 local_7c.st_blksize,iVar8);
      cVar4 = (**(code **)((int)*arg0 + 0x390))(arg0);
      if (cVar4 == '\0') {
        (**(code **)((int)*arg0 + 0x5c))(arg0,iVar8);
        goto LAB_00015560;
      }
      (**(code **)((int)*arg0 + 0x44))(arg0);
    }
    (**(code **)((int)*arg0 + 0x5c))(arg0,iVar8);
    goto LAB_00015961;
  }
  if ((bVar15 & 0xf7) != 0) goto LAB_00015560;
  bVar2 = false;
LAB_00015659:
  pcVar6 = pcVar1 + local_b8;
  pcVar16 = pcVar6 + -1;
  if (pcVar16 < pcVar1) goto LAB_00015560;
  if (pcVar6[-1] != '.') {
    do {
      pcVar16 = pcVar16 + -1;
      if (pcVar16 == pdVar7->d_name + 7) goto LAB_00015560;
    } while (*pcVar16 != '.');
  }
  if ((pcVar6 <= pcVar16) || (pcVar16 < pcVar6 + -5)) goto LAB_00015560;
  iVar8 = (int)pcVar6 - (int)(pcVar16 + 1);
  if (4 < iVar8) {
    iVar8 = 4;
  }
  if (iVar8 < 1) {
    local_a4 = 0;
    uVar10 = 0;
  }
  else {
    iVar9 = 0;
    local_a4 = 0;
    do {
      iVar3 = iVar9 + 1;
      cVar4 = (char)iVar9;
      iVar9 = iVar9 + 1;
      local_a4 = local_a4 | (int)(char)(pcVar16[iVar3] | 0x20) << (cVar4 * '\b' & 0x1fU);
    } while (iVar9 != iVar8);
    uVar10 = local_a4 >> 0x18;
  }
  pcVar16 = *(char **)(arg2 + 8 + uVar10 * 4);
  if (pcVar16 == (char *)0x0) goto LAB_00015560;
  uVar10 = *(uint *)(pcVar16 + 4);
  while (local_a4 != uVar10) {
    pcVar16 = *(char **)(pcVar16 + 8);
    if (pcVar16 == (char *)0x0) goto LAB_00015560;
    uVar10 = *(uint *)(pcVar16 + 4);
  }
  cVar4 = *pcVar16;
  if (cVar4 == '\0') goto LAB_00015560;
  if (bVar18) {
LAB_00015c8f:
    local_7c.st_ctim.tv_sec = 0;
    local_7c.st_size = 0;
    local_7c.st_blksize = 0;
  }
  else if ((bVar15 == 8) && (!bVar2)) {
    if (iVar5 < local_84) {
      local_80[iVar5] = '\0';
      local_84 = iVar5;
    }
    if (local_b8 == 0xffffffff) {
      if (pdVar7->d_name[8] != '\0') {
        sVar14 = 0;
        do {
          local_b8 = sVar14 + 1;
          iVar8 = sVar14 + 9;
          sVar14 = local_b8;
        } while (pdVar7->d_name[iVar8] != '\0');
        goto LAB_00015e37;
      }
    }
    else if (local_b8 != 0) {
LAB_00015e37:
      sVar14 = local_b8 + 1 + local_84;
      if ((int)local_88 < (int)sVar14) {
        sVar11 = local_8c;
        if ((((int)local_8c < 1) && (sVar11 = 0x100, 0xff < (int)local_88)) &&
           (sVar11 = 0x2000, (int)local_88 < 0x2001)) {
          sVar11 = local_88;
        }
        if ((int)sVar14 <= (int)(sVar11 + local_88)) {
          sVar14 = sVar11 + local_88;
        }
        local_80 = realloc(local_80,sVar14);
        local_88 = sVar14;
        if (local_80 == (char *)0x0) goto LAB_00015cb5;
      }
      memcpy(local_80 + local_84,pcVar1,local_b8);
      local_84 = local_84 + local_b8;
      local_80[local_84] = '\0';
    }
    iVar8 = stat(local_80,&local_7c);
    if (iVar8 != 0) goto LAB_00015c8f;
  }
  iVar8 = (**(code **)((int)*arg0 + 0x29c))(arg0,pcVar1);
  if (iVar8 != 0) {
    _JNIEnv::CallVoidMethod
              (arg0,arg3,*(void **)(arg2 + 4),(int)cVar4,local_7c.st_ctim.tv_sec,local_7c.st_size,
               local_7c.st_blksize,iVar8);
    cVar4 = (**(code **)((int)*arg0 + 0x390))(arg0);
    if (cVar4 == '\0') {
      (**(code **)((int)*arg0 + 0x5c))(arg0,iVar8);
      local_9c = local_9c + 1;
      goto LAB_00015560;
    }
    (**(code **)((int)*arg0 + 0x44))(arg0);
  }
  (**(code **)((int)*arg0 + 0x5c))(arg0,iVar8);
LAB_00015961:
  closedir(__dirp);
  local_9c = -5;
  goto LAB_00015811;
}


