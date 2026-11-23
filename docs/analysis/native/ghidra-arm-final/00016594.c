/* Ghidra pseudocode; not original source. __muldi3 */

undefined8 __muldi3(uint param_1,int param_2,uint param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = (param_3 & 0xffff) * (param_1 & 0xffff);
  uVar2 = (param_3 & 0xffff) * (param_1 >> 0x10);
  iVar1 = (param_3 >> 0x10) * (param_1 >> 0x10);
  uVar3 = (uVar4 >> 0x10) + uVar2 + (param_3 >> 0x10) * (param_1 & 0xffff);
  if (uVar3 < uVar2) {
    iVar1 = iVar1 + 0x10000;
  }
  return CONCAT44(param_4 * param_1 + param_2 * param_3 + iVar1 + (uVar3 >> 0x10),
                  uVar3 * 0x10000 + (uVar4 & 0xffff));
}


