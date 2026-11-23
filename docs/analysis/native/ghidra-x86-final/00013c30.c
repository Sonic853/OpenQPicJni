/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifGetThumbnail */

void * Java_com_alensw_jni_JniUtils_exifGetThumbnail(void **arg0,void *arg1,int arg2)

{
  int iVar1;
  void *pvVar2;
  int iVar3;
  
  if (arg2 != 0) {
    if (*(int *)(arg2 + 0x1c) == 0) {
      return (void *)0x0;
    }
    iVar1 = *(int *)(arg2 + 0x20);
    iVar3 = *(int *)(arg2 + 0x1c) + *(int *)(arg2 + 0x2c) + 6;
    if ((iVar3 != 0) && (iVar1 != 0)) {
      pvVar2 = (void *)(**(code **)((int)*arg0 + 0x2c0))(arg0,iVar1);
      if (pvVar2 == (void *)0x0) {
        return (void *)0x0;
      }
      (**(code **)((int)*arg0 + 0x340))(arg0,pvVar2,0,iVar1,iVar3);
      return pvVar2;
    }
  }
  return (void *)0x0;
}


