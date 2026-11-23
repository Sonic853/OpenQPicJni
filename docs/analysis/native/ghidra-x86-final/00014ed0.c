/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fsScanFolders */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */

int Java_com_alensw_jni_JniUtils_fsScanFolders(void **arg0,void *arg1,int arg2,void *arg3,int arg4)

{
  char *__src;
  bool bVar1;
  bool bVar2;
  char cVar3;
  int iVar4;
  DIR *__dirp;
  dirent *pdVar5;
  int iVar6;
  size_t sVar7;
  size_t __size;
  size_t sVar8;
  size_t sVar9;
  int local_90;
  size_t local_8c;
  size_t local_88;
  int local_84;
  char *local_80;
  stat local_7c;
  undefined4 uStack_14;
  
  uStack_14 = 0x14ed9;
  if (arg2 == 0) {
    return -1;
  }
  local_8c = 0;
  local_88 = 0;
  local_84 = 0;
  local_80 = (char *)0x0;
  iVar4 = GetFolderPath(arg0,arg3,&local_8c);
  local_90 = -2;
  if (iVar4 == 0) goto LAB_00014f46;
  __dirp = opendir(local_80);
  if (__dirp == (DIR *)0x0) {
    local_90 = -3;
    goto LAB_00014f46;
  }
  local_90 = 0;
LAB_00014fc0:
  do {
    pdVar5 = readdir(__dirp);
    if (pdVar5 == (dirent *)0x0) goto LAB_000153a1;
    cVar3 = pdVar5->d_name[7];
    __src = pdVar5->d_name + 8;
    if ((cVar3 != '\0') && (cVar3 != '\n')) {
      bVar2 = false;
      goto LAB_000150c4;
    }
    if (iVar4 < local_84) {
      local_80[iVar4] = '\0';
      local_84 = iVar4;
    }
    if (pdVar5->d_name[8] != '\0') {
      sVar9 = 0;
      do {
        sVar7 = sVar9;
        sVar9 = sVar7 + 1;
      } while (pdVar5->d_name[sVar7 + 9] != '\0');
      sVar7 = sVar7 + 2 + local_84;
      if ((int)sVar7 <= (int)local_88) {
LAB_0001507d:
        memcpy(local_80 + local_84,__src,sVar9);
        local_84 = sVar9 + local_84;
        local_80[local_84] = '\0';
        goto LAB_000150a3;
      }
      sVar8 = local_8c;
      if ((((int)local_8c < 1) && (sVar8 = 0x100, 0xff < (int)local_88)) &&
         (sVar8 = 0x2000, (int)local_88 < 0x2001)) {
        sVar8 = local_88;
      }
      __size = sVar8 + local_88;
      if ((int)(sVar8 + local_88) < (int)sVar7) {
        __size = sVar7;
      }
      local_80 = realloc(local_80,__size);
      local_88 = __size;
      if (local_80 != (char *)0x0) goto LAB_0001507d;
      goto LAB_000153b6;
    }
LAB_000150a3:
    iVar6 = stat(local_80,&local_7c);
    if (iVar6 != 0) {
      bVar2 = true;
      goto LAB_000150c4;
    }
  } while ((local_7c.st_mode & 0xf000) == 0x8000);
  bVar2 = true;
  bVar1 = true;
  if ((local_7c.st_mode & 0xf000) == 0x4000) {
    cVar3 = pdVar5->d_name[8];
  }
  else {
LAB_000150c4:
    if (cVar3 != '\x04') goto LAB_00014fc0;
    cVar3 = pdVar5->d_name[8];
    bVar1 = bVar2;
  }
  if ((cVar3 == '.') &&
     ((((arg4 & 2U) == 0 || (pdVar5->d_name[9] == '\0')) ||
      ((pdVar5->d_name[9] == '.' && (pdVar5->d_name[10] == '\0')))))) goto LAB_00014fc0;
  if ((arg4 & 0xf0U) == 0) {
LAB_00015280:
    local_7c.st_ctim.tv_sec = 0;
    local_7c.st_size = 0;
    local_7c.st_blksize = 0;
  }
  else if (!bVar1) {
    if (iVar4 < local_84) {
      local_80[iVar4] = '\0';
      cVar3 = pdVar5->d_name[8];
      local_84 = iVar4;
    }
    if (cVar3 != '\0') {
      sVar9 = 0;
      do {
        sVar7 = sVar9;
        sVar9 = sVar7 + 1;
      } while (pdVar5->d_name[sVar7 + 9] != '\0');
      sVar7 = sVar7 + 2 + local_84;
      if ((int)local_88 < (int)sVar7) {
        sVar8 = local_8c;
        if ((((int)local_8c < 1) && (sVar8 = 0x100, 0xff < (int)local_88)) &&
           (sVar8 = 0x2000, (int)local_88 < 0x2001)) {
          sVar8 = local_88;
        }
        if ((int)sVar7 <= (int)(local_88 + sVar8)) {
          sVar7 = local_88 + sVar8;
        }
        local_80 = realloc(local_80,sVar7);
        local_88 = sVar7;
        if (local_80 == (char *)0x0) {
LAB_000153b6:
          local_88 = 0;
          local_84 = 0;
          goto LAB_000151ef;
        }
      }
      memcpy(local_80 + local_84,__src,sVar9);
      local_84 = sVar9 + local_84;
      local_80[local_84] = '\0';
    }
    iVar6 = stat(local_80,&local_7c);
    if (iVar6 != 0) goto LAB_00015280;
  }
  iVar6 = (**(code **)((int)*arg0 + 0x29c))(arg0,__src);
  if (iVar6 != 0) {
    _JNIEnv::CallVoidMethod
              (arg0,arg3,*(void **)(arg2 + 4),0x44,local_7c.st_ctim.tv_sec,local_7c.st_size,
               local_7c.st_blksize,iVar6);
    cVar3 = (**(code **)((int)*arg0 + 0x390))(arg0);
    if (cVar3 == '\0') {
      (**(code **)((int)*arg0 + 0x5c))(arg0,iVar6);
      local_90 = local_90 + 1;
      goto LAB_00014fc0;
    }
    (**(code **)((int)*arg0 + 0x44))(arg0);
  }
  (**(code **)((int)*arg0 + 0x5c))(arg0,iVar6);
LAB_000151ef:
  closedir(__dirp);
  local_90 = -4;
  goto LAB_00014f46;
LAB_000153a1:
  closedir(__dirp);
LAB_00014f46:
  if (local_80 != (char *)0x0) {
    free(local_80);
  }
  return local_90;
}


