/* Ghidra pseudocode; not original source. __gnu_unwind_execute */

undefined4 __gnu_unwind_execute(undefined4 param_1,undefined4 param_2)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  uint uVar4;
  undefined4 uVar5;
  int iVar6;
  int local_1c [2];
  
  bVar1 = false;
LAB_000171a0:
  do {
    while( true ) {
      uVar2 = FUN_00017144(param_2);
      if (uVar2 == 0xb0) {
        if (!bVar1) {
          _Unwind_VRS_Get(param_1,0,0xe,0,local_1c);
          _Unwind_VRS_Set(param_1,0,0xf,0,local_1c);
          return 0;
        }
        return 0;
      }
      if ((uVar2 & 0x80) != 0) break;
      _Unwind_VRS_Get(param_1,0,0xd,0,local_1c);
      iVar6 = (uVar2 & 0x3f) * 4 + 4;
      if ((int)(uVar2 * 0x2000000) < 0) {
        iVar6 = -iVar6;
      }
      local_1c[0] = local_1c[0] + iVar6;
LAB_0001727c:
      _Unwind_VRS_Set(param_1,0,0xd,0,local_1c);
    }
    uVar4 = uVar2 & 0xf0;
    if (uVar4 == 0x80) {
      uVar4 = FUN_00017144(param_2);
      uVar4 = uVar2 << 8 | uVar4;
      if (uVar4 == 0x8000) {
        return 9;
      }
      iVar6 = _Unwind_VRS_Pop(param_1,0,(uVar4 & 0xfff) << 4,0);
      if (iVar6 != 0) {
        return 9;
      }
      if ((uVar4 & 0x800) != 0) {
        bVar1 = true;
      }
      goto LAB_000171a0;
    }
    if (uVar4 == 0x90) {
      if ((uVar2 & 0xd) == 0xd) {
        return 9;
      }
      _Unwind_VRS_Get(param_1,0,uVar2 & 0xf,0,local_1c);
      goto LAB_0001727c;
    }
    if (uVar4 == 0xa0) {
      uVar4 = 0xff0 >> (~uVar2 & 7) & 0xff0;
      if ((int)(uVar2 << 0x1c) < 0) {
        uVar4 = uVar4 | 0x4000;
      }
      uVar3 = 0;
      uVar5 = uVar3;
    }
    else if (uVar4 == 0xb0) {
      if (uVar2 == 0xb1) {
        uVar4 = FUN_00017144(param_2);
        if (uVar4 == 0) {
          return 9;
        }
        if ((uVar4 & 0xf0) != 0) {
          return 9;
        }
        uVar3 = 0;
        uVar5 = 0;
      }
      else {
        if (uVar2 == 0xb2) {
          _Unwind_VRS_Get(param_1,0,0xd,0,local_1c);
          uVar2 = FUN_00017144(param_2);
          uVar4 = 2;
          while ((uVar2 & 0x80) != 0) {
            local_1c[0] = local_1c[0] + ((uVar2 & 0x7f) << (uVar4 & 0xff));
            uVar4 = uVar4 + 7;
            uVar2 = FUN_00017144(param_2);
          }
          local_1c[0] = local_1c[0] + 0x204 + ((uVar2 & 0x7f) << (uVar4 & 0xff));
          goto LAB_0001727c;
        }
        if (uVar2 == 0xb3) {
          uVar2 = FUN_00017144(param_2);
          uVar4 = (uVar2 & 0xf) + 1 | (uVar2 & 0xf0) << 0xc;
        }
        else {
          if ((uVar2 & 0xfc) == 0xb4) {
            return 9;
          }
          uVar4 = (uVar2 & 7) + 1 | 0x80000;
        }
        uVar3 = 1;
        uVar5 = uVar3;
      }
    }
    else if (uVar4 == 0xc0) {
      if (uVar2 == 0xc6) {
        uVar2 = FUN_00017144(param_2);
        uVar4 = (uVar2 & 0xf) + 1 | (uVar2 & 0xf0) << 0xc;
      }
      else {
        if (uVar2 == 199) {
          uVar4 = FUN_00017144(param_2);
          if (uVar4 == 0) {
            return 9;
          }
          if ((uVar4 & 0xf0) != 0) {
            return 9;
          }
          uVar3 = 4;
          uVar5 = 0;
          goto LAB_00017412;
        }
        if ((uVar2 & 0xf8) != 0xc0) {
          if (uVar2 == 200) {
            uVar2 = FUN_00017144(param_2);
            uVar4 = ((uVar2 & 0xf0) + 0x10) * 0x1000 | (uVar2 & 0xf) + 1;
          }
          else {
            if (uVar2 != 0xc9) {
              return 9;
            }
            uVar2 = FUN_00017144(param_2);
            uVar4 = (uVar2 & 0xf) + 1 | (uVar2 & 0xf0) << 0xc;
          }
          goto LAB_0001740c;
        }
        uVar4 = (uVar2 & 0xf) + 1 | 0xa0000;
      }
      uVar3 = 3;
      uVar5 = uVar3;
    }
    else {
      if ((uVar2 & 0xf8) != 0xd0) {
        return 9;
      }
      uVar4 = (uVar2 & 7) + 1 | 0x80000;
LAB_0001740c:
      uVar3 = 1;
      uVar5 = 5;
    }
LAB_00017412:
    iVar6 = _Unwind_VRS_Pop(param_1,uVar3,uVar4,uVar5);
    if (iVar6 != 0) {
      return 9;
    }
  } while( true );
}


