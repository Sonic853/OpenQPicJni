/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifGetThumbnail */

void * Java_com_alensw_jni_JniUtils_exifGetThumbnail(void **arg0,void *arg1,int arg2)

{
  void *pvVar1;
  code *pcVar2;
  int iVar3;
  int iVar4;
  
  if (arg2 == 0) {
    pvVar1 = (void *)0x0;
  }
  else {
    iVar3 = 0;
    if (*(int *)(arg2 + 0x1c) != 0) {
      iVar3 = *(int *)(arg2 + 0x2c) + *(int *)(arg2 + 0x1c) + 6;
    }
    iVar4 = *(int *)(arg2 + 0x20);
    if (iVar3 == 0) {
      pvVar1 = (void *)0x0;
    }
    else if (iVar4 == 0) {
      pvVar1 = (void *)0x0;
    }
    else {
      pcVar2 = *(code **)((int)*arg0 + 0x2c0);
      pvVar1 = (void *)(*pcVar2)(arg0,iVar4,*arg0,pcVar2,arg0,arg1,arg2);
      if (pvVar1 != (void *)0x0) {
        (**(code **)((int)*arg0 + 0x340))(arg0,pvVar1,0,iVar4,iVar3);
      }
    }
  }
  return pvVar1;
}


