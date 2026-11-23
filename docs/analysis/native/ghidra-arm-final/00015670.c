/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_gifOpenFD */

int Java_com_alensw_jni_JniUtils_gifOpenFD(void **arg0,void *arg1,int arg2,uchar arg3)

{
  undefined2 uVar1;
  uchar uVar2;
  undefined1 *arg0_00;
  __off_t __offset;
  uint __len;
  void *__s1;
  int iVar3;
  void *pvVar4;
  
  if (arg2 == -1) {
    return 0;
  }
  arg0_00 = operator_new(0x39);
  *(undefined4 *)(arg0_00 + 0x29) = 0;
  *(undefined4 *)(arg0_00 + 0x2d) = 0;
  *(undefined4 *)(arg0_00 + 0x31) = 0;
  *(undefined4 *)(arg0_00 + 0x35) = 0;
  arg0_00[0x1c] = '\x01' - (arg3 == '\0');
  *arg0_00 = 0;
  arg0_00[1] = 0;
  arg0_00[2] = 0;
  arg0_00[3] = 0;
  arg0_00[4] = 0;
  arg0_00[5] = 0;
  arg0_00[6] = 0;
  arg0_00[7] = 0;
  arg0_00[8] = 0;
  arg0_00[9] = 0;
  arg0_00[10] = 0;
  arg0_00[0xb] = 0;
  arg0_00[0xc] = 0;
  arg0_00[0xd] = 0;
  arg0_00[0xe] = 0;
  arg0_00[0xf] = 0;
  arg0_00[0x10] = 0;
  arg0_00[0x11] = 0;
  arg0_00[0x12] = 0;
  arg0_00[0x13] = 0;
  arg0_00[0x14] = 0;
  arg0_00[0x15] = 0;
  arg0_00[0x16] = 0;
  arg0_00[0x17] = 0;
  arg0_00[0x18] = 0;
  arg0_00[0x19] = 0;
  arg0_00[0x1a] = 0;
  arg0_00[0x1b] = 0;
  arg0_00[0x1d] = 0;
  arg0_00[0x1e] = 0;
  arg0_00[0x1f] = 0;
  arg0_00[0x20] = 0;
  arg0_00[0x21] = 0;
  arg0_00[0x22] = 0;
  arg0_00[0x23] = 0;
  arg0_00[0x24] = 0;
  arg0_00[0x25] = 0;
  arg0_00[0x26] = 0;
  arg0_00[0x27] = 0;
  arg0_00[0x28] = 0;
  __offset = lseek(arg2,0,1);
  __len = lseek(arg2,0,2);
  lseek(arg2,0,0);
  __s1 = mmap((void *)0x0,__len,1,2,arg2,0);
  arg0_00[1] = (char)((uint)__s1 >> 8);
  arg0_00[2] = (char)((uint)__s1 >> 0x10);
  arg0_00[3] = (char)((uint)__s1 >> 0x18);
  arg0_00[5] = (char)(__len >> 8);
  arg0_00[6] = (char)(__len >> 0x10);
  *arg0_00 = (char)__s1;
  arg0_00[4] = (char)__len;
  arg0_00[7] = (char)(__len >> 0x18);
  arg0_00[8] = 0;
  arg0_00[9] = 0;
  arg0_00[10] = 0;
  arg0_00[0xb] = 0;
  if ((__s1 != (void *)0x0) && (0xd < __len)) {
    arg0_00[0x18] = 0;
    arg0_00[0x19] = 0;
    arg0_00[0x1a] = 0;
    arg0_00[0x1b] = 0;
    arg0_00[0x1d] = 0;
    arg0_00[0x1e] = 0;
    arg0_00[0x1f] = 0;
    arg0_00[0x20] = 0;
    iVar3 = DAT_000158c8;
    arg0_00[0x21] = 0;
    arg0_00[0x22] = 0;
    arg0_00[0x23] = 0;
    arg0_00[0x24] = 0;
    iVar3 = memcmp(__s1,(void *)(iVar3 + 0x1578e),3);
    if (iVar3 == 0) {
      iVar3 = memcmp((void *)((int)__s1 + 3),(void *)(DAT_000158cc + 0x157a8),3);
      if ((iVar3 == 0) ||
         (iVar3 = memcmp((void *)((int)__s1 + 3),(void *)(DAT_000158d0 + 0x157ba),3), iVar3 == 0)) {
        if ((int)(uint)*(byte *)((int)__s1 + 10) >> 7 == 1) {
          iVar3 = 1 << (*(byte *)((int)__s1 + 10) & 7) + 1;
          arg0_00[0x1d] = (char)iVar3;
          arg0_00[0x1e] = (char)((uint)iVar3 >> 8);
          arg0_00[0x1f] = (char)((uint)iVar3 >> 0x10);
          arg0_00[0x20] = (char)((uint)iVar3 >> 0x18);
          pvVar4 = GifImage::BuildColorTable(arg0_00,(void *)((int)__s1 + 0xd),iVar3);
          arg0_00[0x21] = (char)pvVar4;
          arg0_00[0x22] = (char)((uint)pvVar4 >> 8);
          arg0_00[0x23] = (char)((uint)pvVar4 >> 0x10);
          arg0_00[0x24] = (char)((uint)pvVar4 >> 0x18);
          if (pvVar4 == (void *)0x0) goto LAB_0001589a;
          if ((int)(uint)*(byte *)((int)__s1 + 0xb) < *(int *)(arg0_00 + 0x1d)) {
            iVar3 = (uint)*(byte *)((int)__s1 + 0xb) * 4;
            arg0_00[0x18] = *(undefined1 *)(iVar3 + (int)pvVar4);
            arg0_00[0x19] = *(undefined1 *)((int)pvVar4 + iVar3 + 1);
            arg0_00[0x1a] = *(undefined1 *)((int)pvVar4 + iVar3 + 2);
            arg0_00[0x1b] = *(undefined1 *)((int)pvVar4 + iVar3 + 3);
          }
        }
        iVar3 = *(int *)(arg0_00 + 0x1d) * 3 + 0xd;
        arg0_00[8] = (char)iVar3;
        arg0_00[9] = (char)((uint)iVar3 >> 8);
        arg0_00[10] = (char)((uint)iVar3 >> 0x10);
        arg0_00[0xb] = (char)((uint)iVar3 >> 0x18);
        uVar1 = *(undefined2 *)((int)__s1 + 6);
        arg0_00[0xc] = (char)uVar1;
        arg0_00[0xd] = (char)((ushort)uVar1 >> 8);
        arg0_00[0xe] = 0;
        arg0_00[0xf] = 0;
        uVar1 = *(undefined2 *)((int)__s1 + 8);
        arg0_00[0x12] = 0;
        arg0_00[0x10] = (char)uVar1;
        arg0_00[0x11] = (char)((ushort)uVar1 >> 8);
        arg0_00[0x13] = 0;
        do {
          uVar2 = GifImage::FindNextFrame(arg0_00);
        } while (uVar2 != '\0');
        if (0 < *(int *)(arg0_00 + 0x31)) goto LAB_000158b0;
      }
    }
  }
LAB_0001589a:
  GifImage::Close(arg0_00);
  ArrayT<GifImage::Frame>::RemoveAll(arg0_00 + 0x29);
  operator_delete(arg0_00);
  arg0_00 = (undefined1 *)0x0;
LAB_000158b0:
  if (__offset != -1) {
    lseek(arg2,__offset,0);
  }
  return (int)arg0_00;
}


