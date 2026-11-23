/* Ghidra pseudocode; not original source. ParseIFD */

/* ExifParser::ParseIFD(unsigned char const*, unsigned char const*, unsigned char const*, int, int)
    */

uchar ExifParser::ParseIFD(void *arg0,void *arg1,void *arg2,void *arg3,int arg4,int arg5)

{
  void *pvVar1;
  int iVar2;
  ushort *arg1_00;
  int iVar3;
  void *pvVar4;
  uint uVar5;
  int arg5_00;
  void *pvVar6;
  void *pvVar7;
  uint uVar8;
  undefined4 *arg0_00;
  
  if (((((void *)((int)arg2 + 8) <= arg1) && ((void *)((int)arg1 + 2) < arg3)) &&
      (arg5_00 = arg5 + 1, arg5_00 < 5)) && ((uint)arg4 < 4)) {
    arg0_00 = *(undefined4 **)((int)arg0 + arg4 * 4 + 0x30);
    if (arg0_00 == (undefined4 *)0x0) {
      arg0_00 = operator_new(0x10);
      *arg0_00 = 0;
      arg0_00[1] = 0;
      arg0_00[2] = 0;
      arg0_00[3] = 0;
      pvVar1 = calloc(0x20,0x10);
      arg0_00[3] = pvVar1;
      if (pvVar1 != (void *)0x0) {
        arg0_00[1] = 0x20;
      }
      *(undefined4 **)((int)arg0 + arg4 * 4 + 0x30) = arg0_00;
    }
    iVar2 = FUN_00012b70(*(undefined1 *)((int)arg0 + 4),arg1);
    pvVar1 = (void *)((int)arg1 + iVar2 * 0xc + 2);
    pvVar6 = (void *)((int)pvVar1 + 4);
    if (((pvVar6 <= arg3) || (arg3 == (void *)((int)pvVar1 + 2))) || (pvVar1 == arg3)) {
      pvVar7 = (void *)((int)arg1 + 2);
LAB_0001331a:
      do {
        do {
          pvVar4 = pvVar7;
          if ((pvVar4 == (void *)((int)arg1 + iVar2 * 0xc + 2)) ||
             (arg1_00 = ExifDirectory::AddLast(arg0_00), arg1_00 == (ushort *)0x0))
          goto LAB_00013418;
          pvVar7 = (void *)((int)pvVar4 + 0xc);
          if ((arg3 < pvVar7) || (iVar3 = FUN_00012e98(arg0,arg1_00,pvVar4,arg2,arg3), iVar3 == 0))
          {
            FUN_00012b62(arg0_00 + 2);
LAB_00013418:
            if (arg4 != 0) {
              return '\x01';
            }
            if (arg3 <= pvVar6) {
              return '\x01';
            }
            iVar2 = Get32U(arg0,pvVar1);
            if (iVar2 == 0) {
              return '\x01';
            }
            pvVar1 = (void *)((int)arg2 + iVar2);
            if ((arg1 <= pvVar1) && (pvVar1 < pvVar6)) {
              return '\x01';
            }
            ParseIFD(arg0,pvVar1,arg2,arg3,1,arg5_00);
            return '\x01';
          }
        } while (arg4 == 3);
        uVar8 = (uint)*arg1_00;
        if (uVar8 == DAT_00013460) {
          FUN_00012b62(arg0_00 + 2);
          iVar3 = GetIntValue(arg0,arg1_00);
          *(int *)((int)arg0 + 0x1c) = iVar3;
          goto LAB_0001331a;
        }
        if (DAT_00013460 <= uVar8) {
          if (uVar8 == DAT_00013464) {
            FUN_00012b62(arg0_00 + 2);
            iVar3 = Get32U(arg0,*(void **)(arg1_00 + 6));
            pvVar4 = (void *)((int)arg2 + iVar3);
            if ((arg1 <= pvVar4) && (pvVar4 < pvVar6)) goto LAB_0001331a;
            iVar3 = 2;
          }
          else {
            if (uVar8 < DAT_00013464) {
              if (uVar8 == DAT_00013468) {
                FUN_00012b62(arg0_00 + 2);
                iVar3 = GetIntValue(arg0,arg1_00);
                *(int *)((int)arg0 + 0x20) = iVar3;
              }
              goto LAB_0001331a;
            }
            uVar5 = DAT_00013470;
            if (uVar8 != DAT_0001346c) goto LAB_00013376;
            FUN_00012b62(arg0_00 + 2);
            iVar3 = Get32U(arg0,*(void **)(arg1_00 + 6));
            pvVar4 = (void *)((int)arg2 + iVar3);
            if ((arg1 <= pvVar4) && (pvVar4 < pvVar6)) goto LAB_0001331a;
            iVar3 = 3;
          }
          ParseIFD(arg0,pvVar4,arg2,arg3,iVar3,arg5_00);
          goto LAB_0001331a;
        }
        if (uVar8 != 0x112) {
          if (uVar8 != 0x117) {
            uVar5 = 0x111;
LAB_00013376:
            if (uVar8 != uVar5) goto LAB_0001331a;
          }
          FUN_00012b62(arg0_00 + 2);
          goto LAB_0001331a;
        }
        FUN_00012b62(arg0_00 + 2);
        if ((arg4 == 0) && (*(int *)((int)arg0 + 0x18) == 0)) {
          *(int *)((int)arg0 + 0x18) = (int)pvVar4 - (int)arg2;
          iVar3 = GetIntValue(arg0,arg1_00);
          *(int *)((int)arg0 + 0x14) = iVar3;
        }
      } while( true );
    }
  }
  return '\0';
}


