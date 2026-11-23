/* Ghidra pseudocode; not original source. NewByteArray */

/* NewByteArray(_JNIEnv*, void const*, int) */

void * NewByteArray(void **arg0,void *arg1,int arg2)

{
  void *pvVar1;
  code *pcVar2;
  
  if (arg1 == (void *)0x0) {
    pvVar1 = (void *)0x0;
  }
  else if (arg2 < 1) {
    pvVar1 = (void *)0x0;
  }
  else {
    pcVar2 = *(code **)((int)*arg0 + 0x2c0);
    pvVar1 = (void *)(*pcVar2)(arg0,arg2,*arg0,pcVar2,arg0,arg1,arg2);
    if (pvVar1 != (void *)0x0) {
      (**(code **)((int)*arg0 + 0x340))(arg0,pvVar1,0,arg2,arg1);
    }
  }
  return pvVar1;
}


