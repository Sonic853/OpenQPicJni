/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifGet3RealValue */

void * Java_com_alensw_jni_JniUtils_exifGet3RealValue
                 (void **arg0,void *arg1,int arg2,int arg3,uchar arg4)

{
  int iVar1;
  void *arg2_00;
  void *arg3_00;
  void *pvVar2;
  undefined1 local_30 [28];
  
  if (arg2 == 0) {
    pvVar2 = (void *)0x0;
  }
  else {
    iVar1 = FUN_00012d50(arg2,arg3,arg4 != '\0');
    if (iVar1 == 0) {
      pvVar2 = (void *)0x0;
    }
    else {
      arg2_00 = *(void **)(iVar1 + 0xc);
      pvVar2 = (void *)0x0;
      arg3_00 = (void *)((int)arg2_00 + *(int *)(iVar1 + 8));
      if ((void *)((int)arg2_00 + 0x18) <= arg3_00) {
        ExifParser::GetRealValue((void *)arg2,*(ushort *)(iVar1 + 2),arg2_00,arg3_00);
        ExifParser::GetRealValue
                  ((void *)arg2,*(ushort *)(iVar1 + 2),(void *)((int)arg2_00 + 8),arg3_00);
        ExifParser::GetRealValue
                  ((void *)arg2,*(ushort *)(iVar1 + 2),(void *)(*(int *)(iVar1 + 0xc) + 0x10),
                   arg3_00);
        pvVar2 = (void *)(**(code **)((int)*arg0 + 0x2d8))(arg0,3);
        if (pvVar2 != (void *)0x0) {
          (**(code **)((int)*arg0 + 0x358))(arg0,pvVar2,0,3,local_30);
        }
      }
    }
  }
  return pvVar2;
}


