/* Ghidra pseudocode; not original source. Java_com_alensw_jni_JniUtils_exifOpenFD */

int Java_com_alensw_jni_JniUtils_exifOpenFD(void **arg0,void *arg1,int arg2,uchar arg3)

{
  uchar uVar1;
  undefined4 *__s;
  __off_t __offset;
  
  __s = (undefined4 *)0x0;
  if (arg2 != -1) {
    __s = operator_new(0x40);
    memset(__s,0,0x40);
    *__s = 0xffffffff;
    __offset = lseek(arg2,0,1);
    uVar1 = ExifParser::OpenFD(__s,arg2,'\x01' - (arg3 == '\0'));
    if (uVar1 == '\0') {
      ExifParser::Close(__s);
      operator_delete(__s);
      __s = (undefined4 *)0x0;
    }
    if (__offset != -1) {
      lseek(arg2,__offset,0);
    }
  }
  return (int)__s;
}


