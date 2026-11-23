/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifDecodeFrame */

int Java_com_alensw_jni_JniUtils_gifDecodeFrame(void **arg0,void *arg1,int arg2,int arg3,int arg4)

{
  int iVar1;
  int iVar2;
  
  if (((arg2 == 0) || (arg3 < 0)) || (*(int *)(arg2 + 0x31) <= arg3)) {
    iVar1 = 0;
  }
  else {
    iVar1 = 0;
    iVar2 = *(int *)(arg2 + 0x35) + arg3 * 0x28;
    if ((iVar2 != 0) && (arg4 != 0)) {
      GifImage::DecodeFrame((void *)arg2,arg3,(void *)arg4);
      iVar1 = *(int *)(iVar2 + 8);
    }
  }
  return iVar1;
}


