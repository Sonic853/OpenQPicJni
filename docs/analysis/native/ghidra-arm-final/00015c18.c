/* Ghidra pseudocode; not original source. __udivsi3 */

uint __udivsi3(uint param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  
  if (param_2 == 0) {
    uVar1 = 0;
    if (param_1 != 0) {
      uVar1 = 0xffffffff;
    }
    uVar2 = __aeabi_ldiv0(uVar1);
    return uVar2;
  }
  uVar3 = 1;
  uVar2 = 0;
  if (param_2 <= param_1) {
    for (; (param_2 < 0x10000000 && (param_2 < param_1)); param_2 = param_2 << 4) {
      uVar3 = uVar3 << 4;
    }
    for (; (param_2 < 0x80000000 && (param_2 < param_1)); param_2 = param_2 << 1) {
      uVar3 = uVar3 << 1;
    }
    while( true ) {
      if (param_2 <= param_1) {
        param_1 = param_1 - param_2;
        uVar2 = uVar2 | uVar3;
      }
      if (param_2 >> 1 <= param_1) {
        param_1 = param_1 - (param_2 >> 1);
        uVar2 = uVar2 | uVar3 >> 1;
      }
      if (param_2 >> 2 <= param_1) {
        param_1 = param_1 - (param_2 >> 2);
        uVar2 = uVar2 | uVar3 >> 2;
      }
      if (param_2 >> 3 <= param_1) {
        param_1 = param_1 - (param_2 >> 3);
        uVar2 = uVar2 | uVar3 >> 3;
      }
      if ((param_1 == 0) || (uVar3 = uVar3 >> 4, uVar3 == 0)) break;
      param_2 = param_2 >> 4;
    }
  }
  return uVar2;
}


