/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_init */

int Java_com_alensw_jni_JniUtils_init(void **arg0,void *arg1,void *arg2)

{
  char cVar1;
  void *pvVar2;
  char *__src;
  void *pvVar3;
  char *pcVar4;
  void *arg2_00;
  size_t __n;
  size_t sVar5;
  int iVar6;
  
  pvVar2 = _JNIEnv::FindClass(arg0,(void *)(DAT_00015a38 + 0x15948));
  pvVar2 = (void *)(**(code **)((int)*arg0 + 0x54))(arg0,pvVar2);
  iVar6 = DAT_00015a3c + 0x15960;
  arg2_00 = (void *)(DAT_00015a44 + 0x15964);
  **(undefined4 **)(iVar6 + DAT_00015a40) = pvVar2;
  pvVar2 = _JNIEnv::GetMethodID(arg0,pvVar2,arg2_00,(void *)(DAT_00015a48 + 0x15970));
  pvVar3 = (void *)(DAT_00015a50 + 0x1597c);
  **(undefined4 **)(iVar6 + DAT_00015a4c) = pvVar2;
  pvVar2 = _JNIEnv::FindClass(arg0,pvVar3);
  pvVar2 = (void *)(**(code **)((int)*arg0 + 0x54))(arg0,pvVar2);
  **(undefined4 **)(iVar6 + DAT_00015a54) = pvVar2;
  pvVar2 = _JNIEnv::GetMethodID(arg0,pvVar2,arg2_00,(void *)(DAT_00015a58 + 0x1599e));
  pvVar3 = (void *)(DAT_00015a60 + 0x159aa);
  **(undefined4 **)(iVar6 + DAT_00015a5c) = pvVar2;
  pvVar2 = _JNIEnv::FindClass(arg0,pvVar3);
  pvVar2 = _JNIEnv::GetMethodID
                     (arg0,pvVar2,(void *)(DAT_00015a64 + 0x159ba),(void *)(DAT_00015a68 + 0x159bc))
  ;
  **(undefined4 **)(iVar6 + DAT_00015a6c) = pvVar2;
  __src = (char *)(**(code **)((int)*arg0 + 0x2a4))(arg0,arg2,0);
  pcVar4 = __src;
  if (__src != (char *)0x0) {
    do {
      __n = (int)pcVar4 - (int)__src;
      cVar1 = *pcVar4;
      pcVar4 = pcVar4 + 1;
    } while (cVar1 != '\0');
    if ((int)__n <= DAT_00015a70) {
      pvVar2 = *(void **)(iVar6 + DAT_00015a74);
      memcpy(pvVar2,__src,__n);
      sVar5 = __n;
      if (__src[__n - 1] != '/') {
        sVar5 = __n + 1;
        *(undefined1 *)((int)pvVar2 + __n) = 0x2f;
        *(undefined1 *)((int)pvVar2 + sVar5) = 0;
      }
      **(size_t **)(iVar6 + DAT_00015a78) = sVar5;
    }
    (**(code **)((int)*arg0 + 0x2a8))(arg0,arg2,__src);
  }
  iVar6 = gifInit();
  return iVar6;
}


