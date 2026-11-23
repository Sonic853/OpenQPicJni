/* Ghidra pseudocode; not original source. ParseIFD */

/* WARNING: Function: FUN_0001176b replaced with injection: get_pc_thunk_bx */
/* ExifParser::ParseIFD(unsigned char const*, unsigned char const*, unsigned char const*, int, int)
    */

uchar ExifParser::ParseIFD(void *arg0,void *arg1,void *arg2,void *arg3,int arg4,int arg5)

{
  char cVar1;
  int iVar2;
  ushort uVar3;
  int arg5_00;
  void *pvVar4;
  ushort *puVar5;
  byte *arg1_00;
  int *piVar6;
  ushort uVar7;
  byte *pbVar8;
  ushort *puVar9;
  int iVar10;
  uint uVar11;
  byte *pbVar12;
  uint uVar13;
  int iVar14;
  int local_60;
  undefined1 *local_5c;
  undefined1 *local_58;
  byte *local_54;
  byte *local_50;
  byte *local_4c;
  byte *local_48;
  undefined1 *local_44;
  undefined1 *local_40;
  byte *local_3c;
  byte *local_38;
  byte *local_34;
  
  if (((((void *)((int)arg2 + 8U) <= arg1) &&
       (local_5c = (undefined1 *)((int)arg1 + 2), local_5c < arg3)) &&
      (arg5_00 = arg5 + 1, arg5_00 < 5)) && ((uint)arg4 < 4)) {
    piVar6 = *(int **)((int)arg0 + arg4 * 4 + 0x30);
    if (piVar6 == (int *)0x0) {
      piVar6 = operator_new(0x10);
      *piVar6 = 0;
      piVar6[1] = 0;
      piVar6[2] = 0;
      piVar6[3] = 0;
      pvVar4 = calloc(0x20,0x10);
      piVar6[3] = (int)pvVar4;
      if (pvVar4 != (void *)0x0) {
        piVar6[1] = 0x20;
      }
      *(int **)((int)arg0 + arg4 * 4 + 0x30) = piVar6;
    }
    if (*(char *)((int)arg0 + 4) == '\0') {
      uVar3 = *(ushort *)arg1;
    }
    else {
      uVar3 = CONCAT11(*(undefined1 *)arg1,*(undefined1 *)((int)arg1 + 1));
    }
    pbVar12 = (byte *)((int)arg1 + (uint)uVar3 * 0xc + 2);
    pbVar8 = pbVar12 + 4;
    if (((pbVar8 <= arg3) || (arg3 == pbVar12 + 2)) || (pbVar12 == arg3)) {
      if (uVar3 != 0) {
        local_60 = 0;
        local_3c = (byte *)((int)arg1 + 0xb);
        local_38 = (byte *)((int)arg1 + 0xd);
        local_58 = (undefined1 *)((int)arg1 + 3);
        local_40 = (undefined1 *)((int)arg1 + 4);
        local_44 = (undefined1 *)((int)arg1 + 5);
        local_48 = (byte *)((int)arg1 + 6);
        local_4c = (byte *)((int)arg1 + 7);
        local_50 = (byte *)((int)arg1 + 8);
        local_54 = (byte *)((int)arg1 + 9);
        local_34 = arg1;
        do {
          local_34 = local_34 + 0xc;
          iVar10 = piVar6[2];
          iVar2 = piVar6[1];
          iVar14 = iVar10 + 1;
          if (iVar2 < iVar14) {
            iVar10 = *piVar6;
            if (((*piVar6 < 1) && (iVar10 = 0x100, 0xff < iVar2)) &&
               (iVar10 = 0x2000, iVar2 < 0x2001)) {
              iVar10 = iVar2;
            }
            if (iVar14 <= iVar2 + iVar10) {
              iVar14 = iVar2 + iVar10;
            }
            pvVar4 = realloc((void *)piVar6[3],iVar14 << 4);
            piVar6[3] = (int)pvVar4;
            if (pvVar4 == (void *)0x0) {
              piVar6[1] = 0;
              piVar6[2] = 0;
              break;
            }
            iVar10 = piVar6[2];
            piVar6[1] = iVar14;
            iVar14 = iVar10 + 1;
          }
          else {
            pvVar4 = (void *)piVar6[3];
          }
          piVar6[2] = iVar14;
          puVar5 = (ushort *)((int)pvVar4 + iVar10 * 0x10);
          if (puVar5 == (ushort *)0x0) break;
          if (arg3 < (void *)((int)arg1 + local_60 + 0xe)) {
LAB_00011b7c:
            if (0 < iVar14) {
              piVar6[2] = iVar14 + -1;
            }
            break;
          }
          cVar1 = *(char *)((int)arg0 + 4);
          if (cVar1 != '\0') {
            *puVar5 = CONCAT11(*local_5c,*local_58);
            uVar7 = CONCAT11(*local_40,*local_44);
            puVar5[1] = uVar7;
            uVar11 = (uint)*local_48 << 0x18 | (uint)*local_4c << 0x10 | (uint)*local_54 |
                     (uint)*local_50 << 8;
            *(uint *)(puVar5 + 2) = uVar11;
            if ((ushort)(uVar7 - 1) < 0xc) goto LAB_000119a3;
LAB_00011b79:
            iVar14 = piVar6[2];
            goto LAB_00011b7c;
          }
          *puVar5 = CONCAT11(*local_58,*local_5c);
          uVar7 = CONCAT11(*local_44,*local_40);
          puVar5[1] = uVar7;
          uVar11 = (uint)*local_54 << 0x18 | (uint)*local_50 << 0x10 | (uint)*local_48 |
                   (uint)*local_4c << 8;
          *(uint *)(puVar5 + 2) = uVar11;
          if (0xb < (ushort)(uVar7 - 1)) goto LAB_00011b79;
LAB_000119a3:
          uVar11 = *(ushort *)(&DAT_00018d90 + (uint)uVar7 * 2) * uVar11;
          *(uint *)(puVar5 + 4) = uVar11;
          if (uVar11 < 5) {
            puVar9 = (ushort *)((int)arg1 + local_60 + 10);
            *(ushort **)(puVar5 + 6) = puVar9;
          }
          else {
            if (cVar1 == '\0') {
              uVar13 = (uint)*local_38 << 0x18 | (uint)*local_34 << 0x10 |
                       (uint)*(byte *)((int)arg1 + local_60 + 10) | (uint)*local_3c << 8;
            }
            else {
              uVar13 = (uint)*local_38 | (uint)*(byte *)((int)arg1 + local_60 + 10) << 0x18 |
                       (uint)*local_3c << 0x10 | (uint)*local_34 << 8;
            }
            puVar9 = (ushort *)(uVar13 + (int)arg2);
            *(ushort **)(puVar5 + 6) = puVar9;
          }
          if ((puVar9 <= arg2) || (arg3 < (ushort *)(uVar11 + (int)puVar9))) goto LAB_00011b79;
          if (arg4 == 3) goto LAB_00011a40;
          uVar7 = *puVar5;
          if (uVar7 == 0x201) {
            if (0 < piVar6[2]) {
              piVar6[2] = piVar6[2] + -1;
            }
            switch(puVar5[1]) {
            default:
              uVar11 = 0;
              break;
            case 1:
              uVar11 = (uint)(byte)*puVar9;
              break;
            case 3:
              if (*(char *)((int)arg0 + 4) == '\0') {
                uVar7 = *puVar9;
              }
              else {
                uVar7 = CONCAT11((byte)*puVar9,*(byte *)((int)puVar9 + 1));
              }
              uVar11 = (uint)uVar7;
              break;
            case 4:
              if (*(char *)((int)arg0 + 4) != '\0') {
                uVar11 = (uint)(byte)*puVar9;
                goto LAB_000122ba;
              }
              uVar11 = (uint)*(byte *)((int)puVar9 + 3);
LAB_00011f8d:
              uVar11 = uVar11 << 0x18 | (uint)(byte)puVar9[1] << 0x10 | (uint)(byte)*puVar9 |
                       (uint)*(byte *)((int)puVar9 + 1) << 8;
              break;
            case 6:
              uVar11 = (uint)(char)(byte)*puVar9;
              break;
            case 8:
              if (*(char *)((int)arg0 + 4) == '\0') {
                uVar7 = *puVar9;
              }
              else {
                uVar7 = CONCAT11((byte)*puVar9,*(byte *)((int)puVar9 + 1));
              }
              uVar11 = (uint)(short)uVar7;
              break;
            case 9:
              if (*(char *)((int)arg0 + 4) == '\0') {
                uVar11 = (uint)(char)*(byte *)((int)puVar9 + 3);
                goto LAB_00011f8d;
              }
              uVar11 = (uint)(char)(byte)*puVar9;
LAB_000122ba:
              uVar11 = uVar11 << 0x18 | (uint)*(byte *)((int)puVar9 + 1) << 0x10 |
                       (uint)*(byte *)((int)puVar9 + 3) | (uint)(byte)puVar9[1] << 8;
            }
            *(uint *)((int)arg0 + 0x1c) = uVar11;
          }
          else if (uVar7 < 0x202) {
            if (uVar7 == 0x112) {
              if (0 < piVar6[2]) {
                piVar6[2] = piVar6[2] + -1;
              }
              if ((arg4 == 0) && (*(int *)((int)arg0 + 0x18) == 0)) {
                *(int *)((int)arg0 + 0x18) = (int)local_5c - (int)arg2;
                switch(puVar5[1]) {
                default:
                  uVar11 = 0;
                  break;
                case 1:
                  uVar11 = (uint)(byte)*puVar9;
                  break;
                case 3:
                  if (*(char *)((int)arg0 + 4) == '\0') {
                    uVar7 = *puVar9;
                  }
                  else {
                    uVar7 = CONCAT11((byte)*puVar9,*(byte *)((int)puVar9 + 1));
                  }
                  uVar11 = (uint)uVar7;
                  break;
                case 4:
                  if (*(char *)((int)arg0 + 4) != '\0') {
                    uVar11 = (uint)(byte)*puVar9;
                    goto LAB_00012304;
                  }
                  uVar11 = (uint)*(byte *)((int)puVar9 + 3);
LAB_0001212c:
                  uVar11 = uVar11 << 0x18 | (uint)(byte)puVar9[1] << 0x10 | (uint)(byte)*puVar9 |
                           (uint)*(byte *)((int)puVar9 + 1) << 8;
                  break;
                case 6:
                  uVar11 = (uint)(char)(byte)*puVar9;
                  break;
                case 8:
                  if (*(char *)((int)arg0 + 4) == '\0') {
                    uVar7 = *puVar9;
                  }
                  else {
                    uVar7 = CONCAT11((byte)*puVar9,*(byte *)((int)puVar9 + 1));
                  }
                  uVar11 = (uint)(short)uVar7;
                  break;
                case 9:
                  if (*(char *)((int)arg0 + 4) == '\0') {
                    uVar11 = (uint)(char)*(byte *)((int)puVar9 + 3);
                    goto LAB_0001212c;
                  }
                  uVar11 = (uint)(char)(byte)*puVar9;
LAB_00012304:
                  uVar11 = uVar11 << 0x18 | (uint)*(byte *)((int)puVar9 + 1) << 0x10 |
                           (uint)*(byte *)((int)puVar9 + 3) | (uint)(byte)puVar9[1] << 8;
                }
                *(uint *)((int)arg0 + 0x14) = uVar11;
              }
            }
            else if ((uVar7 == 0x117) || (uVar7 == 0x111)) {
LAB_00011a2d:
              if (0 < piVar6[2]) {
                piVar6[2] = piVar6[2] + -1;
              }
            }
          }
          else if (uVar7 == 0x8769) {
            if (0 < piVar6[2]) {
              piVar6[2] = piVar6[2] + -1;
            }
            if (*(char *)((int)arg0 + 4) == '\0') {
              uVar11 = (uint)*(byte *)((int)puVar9 + 3) << 0x18 | (uint)(byte)puVar9[1] << 0x10 |
                       (uint)(byte)*puVar9 | (uint)*(byte *)((int)puVar9 + 1) << 8;
            }
            else {
              uVar11 = (uint)(byte)*puVar9 << 0x18 | (uint)*(byte *)((int)puVar9 + 1) << 0x10 |
                       (uint)*(byte *)((int)puVar9 + 3) | (uint)(byte)puVar9[1] << 8;
            }
            arg1_00 = (byte *)(uVar11 + (int)arg2);
            if ((arg1_00 < arg1) || (pbVar8 <= arg1_00)) {
              iVar14 = 2;
LAB_00011dd6:
              ParseIFD(arg0,arg1_00,arg2,arg3,iVar14,arg5_00);
            }
          }
          else if (uVar7 < 0x876a) {
            if (uVar7 == 0x202) {
              if (0 < piVar6[2]) {
                piVar6[2] = piVar6[2] + -1;
              }
              switch(puVar5[1]) {
              default:
                uVar11 = 0;
                break;
              case 1:
                uVar11 = (uint)(byte)*puVar9;
                break;
              case 3:
                if (*(char *)((int)arg0 + 4) == '\0') {
                  uVar7 = *puVar9;
                }
                else {
                  uVar7 = CONCAT11((byte)*puVar9,*(byte *)((int)puVar9 + 1));
                }
                uVar11 = (uint)uVar7;
                break;
              case 4:
                if (*(char *)((int)arg0 + 4) != '\0') {
                  uVar11 = (uint)(byte)*puVar9;
                  goto LAB_00012292;
                }
                uVar11 = (uint)*(byte *)((int)puVar9 + 3);
LAB_00011ffd:
                uVar11 = uVar11 << 0x18 | (uint)(byte)puVar9[1] << 0x10 | (uint)(byte)*puVar9 |
                         (uint)*(byte *)((int)puVar9 + 1) << 8;
                break;
              case 6:
                uVar11 = (uint)(char)(byte)*puVar9;
                break;
              case 8:
                if (*(char *)((int)arg0 + 4) == '\0') {
                  uVar7 = *puVar9;
                }
                else {
                  uVar7 = CONCAT11((byte)*puVar9,*(byte *)((int)puVar9 + 1));
                }
                uVar11 = (uint)(short)uVar7;
                break;
              case 9:
                if (*(char *)((int)arg0 + 4) == '\0') {
                  uVar11 = (uint)(char)*(byte *)((int)puVar9 + 3);
                  goto LAB_00011ffd;
                }
                uVar11 = (uint)(char)(byte)*puVar9;
LAB_00012292:
                uVar11 = uVar11 << 0x18 | (uint)*(byte *)((int)puVar9 + 1) << 0x10 |
                         (uint)*(byte *)((int)puVar9 + 3) | (uint)(byte)puVar9[1] << 8;
              }
              *(uint *)((int)arg0 + 0x20) = uVar11;
            }
          }
          else if (uVar7 == 0x8825) {
            if (0 < piVar6[2]) {
              piVar6[2] = piVar6[2] + -1;
            }
            if (*(char *)((int)arg0 + 4) == '\0') {
              uVar11 = (uint)*(byte *)((int)puVar9 + 3) << 0x18 | (uint)(byte)puVar9[1] << 0x10 |
                       (uint)(byte)*puVar9 | (uint)*(byte *)((int)puVar9 + 1) << 8;
            }
            else {
              uVar11 = (uint)(byte)*puVar9 << 0x18 | (uint)*(byte *)((int)puVar9 + 1) << 0x10 |
                       (uint)*(byte *)((int)puVar9 + 3) | (uint)(byte)puVar9[1] << 8;
            }
            arg1_00 = (byte *)(uVar11 + (int)arg2);
            if ((arg1_00 < arg1) || (pbVar8 <= arg1_00)) {
              iVar14 = 3;
              goto LAB_00011dd6;
            }
          }
          else if (uVar7 == 0xa005) goto LAB_00011a2d;
LAB_00011a40:
          local_60 = local_60 + 0xc;
          local_5c = local_5c + 0xc;
          local_3c = local_3c + 0xc;
          local_38 = local_38 + 0xc;
          local_58 = local_58 + 0xc;
          local_40 = local_40 + 0xc;
          local_44 = local_44 + 0xc;
          local_48 = local_48 + 0xc;
          local_4c = local_4c + 0xc;
          local_50 = local_50 + 0xc;
          local_54 = local_54 + 0xc;
        } while (local_60 != ((uVar3 - 1 & 0xffff) * 3 + 3) * 4);
      }
      if (arg4 != 0) {
        return '\x01';
      }
      if (arg3 <= pbVar8) {
        return '\x01';
      }
      if (*(char *)((int)arg0 + 4) == '\0') {
        uVar11 = (uint)pbVar12[3] << 0x18 | (uint)pbVar12[2] << 0x10 | (uint)*pbVar12 |
                 (uint)pbVar12[1] << 8;
      }
      else {
        uVar11 = (uint)*pbVar12 << 0x18 | (uint)pbVar12[1] << 0x10 | (uint)pbVar12[3] |
                 (uint)pbVar12[2] << 8;
      }
      if (uVar11 == 0) {
        return '\x01';
      }
      pbVar12 = (byte *)(uVar11 + (int)arg2);
      if ((arg1 <= pbVar12) && (pbVar12 < pbVar8)) {
        return '\x01';
      }
      ParseIFD(arg0,pbVar12,arg2,arg3,1,arg5_00);
      return '\x01';
    }
  }
  return '\0';
}


