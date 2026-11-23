/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifGetValue */

void * Java_com_alensw_jni_JniUtils_exifGetValue
                 (void **arg0,void *arg1,int arg2,int arg3,uchar arg4)

{
  void *pvVar1;
  uint uVar2;
  char *pcVar3;
  char *arg1_00;
  int iVar4;
  char *pcVar5;
  double arg1_01;
  
  if (arg2 == 0) {
    pvVar1 = (void *)0x0;
  }
  else {
    pvVar1 = (void *)FUN_00012d50(arg2,arg3,arg4 != '\0',arg3,arg3);
    if (pvVar1 == (void *)0x0) {
      pvVar1 = (void *)0x0;
    }
    else {
      uVar2 = *(ushort *)((int)pvVar1 + 2) - 1;
      if ((uVar2 & 0xffff) < 0xc) {
        uVar2 = 1 << (uVar2 & 0xff);
        if ((uVar2 & 0x1ad) == 0) {
          if ((uVar2 & 0xe10) == 0) {
            if ((uVar2 & 2) == 0) {
              pvVar1 = (void *)0x0;
            }
            else {
              iVar4 = *(int *)((int)pvVar1 + 8);
              arg1_00 = *(char **)((int)pvVar1 + 0xc);
              if (0 < iVar4) {
                pcVar3 = arg1_00 + iVar4;
                pcVar5 = arg1_00;
                if (arg1_00 == (char *)0x0) {
                  iVar4 = 0;
                }
                else {
                  do {
                    iVar4 = (int)pcVar5 - (int)arg1_00;
                    if (*pcVar5 == '\0') break;
                    pcVar5 = pcVar5 + 1;
                  } while (pcVar5 <= pcVar3);
                }
              }
              pvVar1 = NewByteArray(arg0,arg1_00,iVar4);
            }
          }
          else {
            arg1_01 = ExifParser::GetRealValue
                                ((void *)arg2,*(ushort *)((int)pvVar1 + 2),
                                 *(void **)((int)pvVar1 + 0xc),
                                 (void *)((int)*(void **)((int)pvVar1 + 0xc) +
                                         *(int *)((int)pvVar1 + 8)));
            pvVar1 = NewDoubleObject(arg0,arg1_01);
          }
        }
        else {
          iVar4 = ExifParser::GetIntValue((void *)arg2,pvVar1);
          pvVar1 = NewIntegerObject(arg0,iVar4);
        }
      }
      else {
        pvVar1 = (void *)0x0;
      }
    }
  }
  return pvVar1;
}


