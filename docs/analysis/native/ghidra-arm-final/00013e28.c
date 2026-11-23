/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_fsInitExtensions */

void Java_com_alensw_jni_JniUtils_fsInitExtensions(void **arg0,void *arg1,int arg2,void *arg3)

{
  byte *pbVar1;
  char cVar2;
  uint uVar3;
  char *__s;
  size_t sVar4;
  char *pcVar5;
  char *pcVar6;
  uint uVar7;
  char *pcVar8;
  uint uVar9;
  int iVar10;
  char *pcVar11;
  int iVar12;
  
  if (arg2 != 0) {
    FileTypeMap::RemoveAll((void *)(arg2 + 8));
    __s = (char *)(**(code **)((int)*arg0 + 0x2a4))(arg0,arg3,0);
    if (__s != (char *)0x0) {
      sVar4 = strlen(__s);
      pcVar5 = __s + sVar4;
      for (pcVar8 = __s; (pcVar11 = pcVar5, pcVar8 < pcVar5 && (pcVar11 = pcVar8, *pcVar8 != '/'));
          pcVar8 = pcVar8 + 1) {
      }
      while (pcVar8 = pcVar11, pcVar11 = pcVar8, pcVar8 < pcVar5 + -2) {
        do {
          pcVar11 = pcVar11 + 1;
          if (pcVar11 == pcVar5) break;
        } while (*pcVar11 != '/');
        cVar2 = pcVar8[1];
        if ((cVar2 == 'I') || (cVar2 == 'V')) {
          iVar12 = (int)pcVar11 - (int)(pcVar8 + 2);
          if (0 < iVar12) {
            pcVar6 = operator_new(0xc);
            *pcVar6 = cVar2;
            if (4 < iVar12) {
              iVar12 = 4;
            }
            uVar9 = 0;
            uVar7 = 0;
            do {
              pbVar1 = (byte *)(pcVar8 + 2 + uVar7);
              uVar3 = uVar7 & 0x1f;
              uVar7 = uVar7 + 1;
              uVar9 = uVar9 | (*pbVar1 | 0x20) << (uVar3 << 3);
            } while ((int)uVar7 < iVar12);
            pcVar6[8] = '\0';
            pcVar6[9] = '\0';
            pcVar6[10] = '\0';
            pcVar6[0xb] = '\0';
            *(uint *)(pcVar6 + 4) = uVar9;
            iVar10 = arg2 + (uVar9 >> 0x18) * 4;
            iVar12 = *(int *)(iVar10 + 8);
            if (iVar12 == 0) {
              *(char **)(iVar10 + 8) = pcVar6;
            }
            else {
              do {
                iVar10 = iVar12;
                iVar12 = *(int *)(iVar10 + 8);
              } while (iVar12 != 0);
              *(char **)(iVar10 + 8) = pcVar6;
            }
          }
        }
      }
      (**(code **)((int)*arg0 + 0x2a8))(arg0,arg3,__s);
    }
  }
  return;
}


