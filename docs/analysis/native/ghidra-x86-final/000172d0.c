/* Ghidra pseudocode; not original source. gifInit */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */
/* gifInit() */

int gifInit(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined *puVar3;
  
  iVar1 = dlopen("libjnigraphics.so",1);
  if (iVar1 != 0) {
    uVar2 = dlsym(iVar1,"AndroidBitmap_getInfo");
    *(undefined4 *)PTR_s_getInfo_0001af58 = uVar2;
    uVar2 = dlsym(iVar1,"AndroidBitmap_lockPixels");
    *(undefined4 *)PTR_s_lockPixels_0001af5c = uVar2;
    iVar1 = dlsym(iVar1,"AndroidBitmap_unlockPixels");
    *(int *)PTR_s_unlockPixels_0001af60 = iVar1;
    return iVar1;
  }
  *(undefined4 *)PTR_s_getInfo_0001af58 = 0;
  *(undefined4 *)PTR_s_lockPixels_0001af5c = 0;
  puVar3 = PTR_s_unlockPixels_0001af60;
  *(undefined4 *)PTR_s_unlockPixels_0001af60 = 0;
  return (int)puVar3;
}


