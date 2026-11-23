/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fsScanFolders */

int Java_com_alensw_jni_JniUtils_fsScanFolders(void **arg0,void *arg1,int arg2,void *arg3,int arg4)

{
  char cVar1;
  uchar uVar2;
  int iVar3;
  DIR *__dirp;
  dirent *pdVar4;
  int iVar5;
  char *arg3_00;
  bool bVar6;
  int local_b0;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  char *local_84;
  stat sStack_80;
  
  if (arg2 == 0) {
    return -1;
  }
  local_8c = 0;
  local_88 = 0;
  local_84 = (char *)0x0;
  local_90 = 0;
  iVar3 = GetFolderPath(arg0,arg3,&local_90);
  if (iVar3 == 0) {
    local_b0 = 2;
  }
  else {
    __dirp = opendir(local_84);
    if (__dirp != (DIR *)0x0) {
      local_b0 = 0;
LAB_00013ff2:
      do {
        pdVar4 = readdir(__dirp);
        bVar6 = false;
        if (pdVar4 == (dirent *)0x0) goto LAB_000140e2;
        cVar1 = pdVar4->d_name[7];
        arg3_00 = pdVar4->d_name + 8;
        if ((cVar1 != '\n') && (cVar1 != '\0')) {
          bVar6 = false;
          goto LAB_00014056;
        }
        StringT<char>::SetLength((StringT<char> *)&local_90,iVar3);
        iVar5 = StringT<char>::Add((StringT<char> *)&local_90,arg3_00,-1);
        if (iVar5 == 0) goto LAB_000140e0;
        iVar5 = stat(local_84,&sStack_80);
        if (iVar5 != 0) {
          bVar6 = true;
          goto LAB_00014056;
        }
      } while ((sStack_80.st_mode & 0xf000) == 0x8000);
      bVar6 = true;
      if ((sStack_80.st_mode & 0xf000) != 0x4000) {
LAB_00014056:
        if (cVar1 != '\x04') goto LAB_00013ff2;
      }
      if ((pdVar4->d_name[8] == '.') &&
         ((((arg4 & 2U) == 0 || (pdVar4->d_name[9] == '\0')) ||
          ((pdVar4->d_name[9] == '.' && (pdVar4->d_name[10] == '\0')))))) goto LAB_00013ff2;
      if ((arg4 & 0xf0U) == 0) {
        sStack_80.st_blksize = 0;
        sStack_80.st_blocks = 0;
        sStack_80.__unused4 = 0;
      }
      else if (!bVar6) {
        StringT<char>::SetLength((StringT<char> *)&local_90,iVar3);
        iVar5 = StringT<char>::Add((StringT<char> *)&local_90,arg3_00,-1);
        if (iVar5 == 0) goto LAB_000140e0;
        iVar5 = stat(local_84,&sStack_80);
        if (iVar5 != 0) {
          sStack_80.st_blksize = 0;
          sStack_80.st_blocks = 0;
          sStack_80.__unused4 = 0;
        }
      }
      uVar2 = FileScanner::AddToFolder((void *)arg2,arg0,arg3,arg3_00,'D',&sStack_80);
      if (uVar2 != '\0') {
        local_b0 = local_b0 + 1;
        goto LAB_00013ff2;
      }
LAB_000140e0:
      bVar6 = true;
      goto LAB_000140e2;
    }
    local_b0 = 3;
  }
LAB_000140f8:
  local_b0 = -local_b0;
LAB_000140fa:
  if (local_84 != (char *)0x0) {
    free(local_84);
  }
  return local_b0;
LAB_000140e2:
  closedir(__dirp);
  if (!bVar6) goto LAB_000140fa;
  local_b0 = 4;
  goto LAB_000140f8;
}


