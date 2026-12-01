/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00016d54  entry: 0x00016d54
 * Size: 1118 bytes   Signature: undefined FUN_00016d54(void)
 */

undefined8 FUN_00016d54(byte *param_1,uint param_2,int param_3)

{
  undefined4 uVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int *piVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  
  iVar10 = *DAT_00017064;
  iVar3 = FUN_0001d464();
  if (iVar3 == 0) {
    bVar2 = *DAT_00017068;
    uVar6 = DAT_0001706c;
    if ((char)bVar2 < '\0') {
      uVar11 = bVar2 & 3;
      if ((bVar2 & 3) == 0) {
        uVar6 = uVar11;
      }
      else if (uVar11 == 1) {
        uVar6 = DAT_00017080 + 1;
      }
      else if (uVar11 != 2) {
        uVar6 = DAT_000171e0;
      }
    }
  }
  else {
    uVar6 = 0;
  }
  if ((param_1[0xd] != 0) && (bVar2 = param_1[0xd] - 1, param_1[0xd] = bVar2, bVar2 == 0)) {
    (*DAT_00017070)(0);
  }
  if (param_1[0xe] != param_2) {
    FUN_0000109a(param_1);
    param_1[0xe] = (byte)param_2;
  }
  uVar4 = *DAT_00017074;
  uVar11 = ~uVar4;
  uVar9 = uVar11 & 0xe;
  if (uVar9 == param_1[1]) {
    bVar2 = param_1[3];
    if ((bVar2 < 2) && (param_1[3] = bVar2 + 1, bVar2 != 1)) goto LAB_00016e2c;
    uVar7 = (uint)*param_1;
    iVar3 = 0;
    if (uVar9 != uVar7) {
      param_1[3] = 0;
      *param_1 = (byte)uVar9;
      bVar2 = param_1[0x10];
      if ((uVar11 & 0xc) == 0xc && bVar2 == 0) {
        param_1[0x10] = 1;
        uVar1 = DAT_00017078;
        param_1[0x11] = 0;
        *(int *)(param_1 + 0x2c) = iVar10;
        param_1[4] = 0;
        param_1[5] = 0;
        param_1[6] = 0;
        param_1[7] = 0;
        *(undefined4 *)(param_1 + 8) = uVar1;
        FUN_00016d40(param_1);
        bVar2 = param_1[0x10];
      }
      uVar11 = (uVar4 & 0xff | 0xf1) & uVar7;
      uVar9 = uVar9 & (uVar7 ^ 0xff);
      if (bVar2 == 0) {
        if (param_3 != 0) goto LAB_00016e8e;
      }
      else {
        if ((*param_1 & 0xc) == 0) {
          param_1[0x10] = 0;
          param_1[0x11] = 0;
          param_1[10] = 0;
          param_1[0xb] = 0;
        }
        if ((*param_1 & 0xc) == 0 && param_3 == 0) {
          uVar11 = uVar11 & 2;
          uVar9 = uVar9 & 2;
        }
        else {
LAB_00016e8e:
          uVar11 = 0;
          uVar9 = 0;
        }
      }
      iVar5 = FUN_0001d464();
      if ((int)(uVar9 * 0x10000000) < 0) {
        if (param_2 == 0) {
          if ((iVar5 == 0) && (param_1[4] != 0)) {
            if ((uVar6 == 0) || (uVar6 < (uint)(*DAT_000171d4 - *(int *)(param_1 + 0x24)))) {
              iVar3 = 8;
              param_1[4] = 0;
            }
            else {
              param_1[8] = 1;
              param_1[4] = 0;
              FUN_000010bc(param_1,8);
              iVar3 = 3;
            }
          }
          else {
            iVar3 = 0;
          }
          if (param_1[8] == 0) {
            *(int *)(param_1 + 0x24) = iVar10;
            *(int *)(param_1 + 0x1c) = iVar10;
            param_1[10] = 0;
            param_1[6] = 0;
          }
        }
        else {
          iVar3 = 1;
        }
      }
      else {
        iVar3 = 0;
      }
      if ((int)(uVar9 << 0x1d) < 0) {
        if (param_2 == 0) {
          if ((iVar5 == 0) && (param_1[5] != 0)) {
            if ((uVar6 == 0) || (uVar6 < (uint)(*DAT_000171d4 - *(int *)(param_1 + 0x28)))) {
              iVar3 = 9;
              param_1[5] = 0;
            }
            else {
              param_1[9] = 1;
              param_1[5] = 0;
              FUN_000010bc(param_1,0x10);
              iVar3 = 4;
            }
          }
          if (param_1[9] == 0) {
            *(int *)(param_1 + 0x28) = iVar10;
            *(int *)(param_1 + 0x20) = iVar10;
            param_1[0xb] = 0;
            param_1[7] = 0;
          }
        }
        else {
          iVar3 = 2;
        }
      }
      if ((int)(uVar9 << 0x1e) < 0) {
        bVar2 = 0;
        param_1[0xc] = 0;
        param_1[2] = 0;
        *(int *)(param_1 + 0x14) = iVar10;
        if (param_2 == 0) {
          if ((param_1[0xf] & 1) == 0) {
            bVar2 = 0;
          }
          else {
            if (DAT_000171d8 + 1 <= (uint)(*DAT_000171d4 - *(int *)(param_1 + 0x18))) {
              param_1[0xf] = 0;
              FUN_000010bc(param_1,0x40);
              if (iVar3 == 0) {
                iVar3 = 5;
              }
              goto LAB_00016fb2;
            }
            bVar2 = 2;
          }
        }
        param_1[0xf] = bVar2;
      }
LAB_00016fb2:
      if ((int)(uVar11 << 0x1c) < 0) {
        if (param_1[10] == 0) {
          if (param_2 == 0) {
            if (param_1[8] == 0) {
              if (param_1[6] == 0) {
                if (iVar5 == 2) {
                  FUN_000010bc(param_1,8);
                  iVar3 = 3;
                }
                else if (uVar6 == 0) {
                  iVar3 = 8;
                }
                else {
                  *(int *)(param_1 + 0x24) = iVar10;
                  param_1[4] = 1;
                }
              }
              else {
                param_1[6] = 0;
                iVar3 = 0xc;
              }
            }
            else {
              param_1[8] = 0;
            }
          }
        }
        else {
          param_1[10] = 0;
        }
      }
      if ((int)(uVar11 << 0x1d) < 0) {
        if (param_1[0xb] == 0) {
          if (param_2 == 0) {
            if (param_1[9] == 0) {
              if (param_1[7] == 0) {
                if (iVar5 == 2) {
                  FUN_000010bc(param_1,0x10);
                  iVar3 = 4;
                }
                else if (uVar6 == 0) {
                  iVar3 = 9;
                }
                else {
                  *(int *)(param_1 + 0x28) = iVar10;
                  param_1[5] = 1;
                }
              }
              else {
                param_1[7] = 0;
                iVar3 = 0xc;
              }
            }
            else {
              param_1[9] = 0;
            }
          }
        }
        else {
          param_1[0xb] = 0;
        }
      }
      if ((int)(uVar11 << 0x1e) < 0) {
        if (param_1[0xc] == 0) {
          if (param_1[2] == 0) {
            if (param_2 == 0) {
              if ((int)((uint)param_1[0xf] << 0x1e) < 0) {
                param_1[0xf] = 0;
                iVar3 = 6;
              }
              else {
                *(int *)(param_1 + 0x18) = iVar10;
                param_1[0xf] = 1;
              }
            }
            else {
              iVar3 = 5;
            }
          }
        }
        else {
          param_1[0xc] = 0;
        }
        param_1[0x14] = 0;
        param_1[0x15] = 0;
        param_1[0x16] = 0;
        param_1[0x17] = 0;
        param_1[2] = 0;
      }
    }
  }
  else {
    param_1[3] = 1;
    param_1[1] = (byte)uVar9;
LAB_00016e2c:
    iVar3 = 0;
  }
  piVar8 = DAT_00017064;
  iVar10 = *DAT_00017064;
  if (param_1[0x10] == 0) {
    if (param_3 == 0) {
      if (param_2 == 0) {
        uVar11 = (uint)*param_1;
        if (((param_1[10] == 0) && ((int)(uVar11 << 0x1c) < 0)) && (param_1[8] == 0)) {
          if (param_1[6] == 0) {
            if (DAT_000171dc < (uint)(*DAT_00017064 - *(int *)(param_1 + 0x1c))) {
              param_1[4] = 0;
              param_1[6] = 1;
              goto LAB_0001703e;
            }
          }
          else {
            piVar8 = DAT_000171d4;
            if (DAT_000171e4 < (uint)(*DAT_00017064 - *(int *)(param_1 + 0x24))) {
LAB_0001703e:
              iVar3 = 10;
              *(int *)(param_1 + 0x24) = iVar10;
            }
          }
        }
        if (((param_1[0xb] == 0) && ((int)(uVar11 << 0x1d) < 0)) && (param_1[9] == 0)) {
          if (param_1[7] == 0) {
            if (DAT_000171dc < (uint)(*piVar8 - *(int *)(param_1 + 0x20))) {
              *(int *)(param_1 + 0x28) = iVar10;
              param_1[5] = 0;
              param_1[7] = 1;
              goto LAB_0001709a;
            }
          }
          else if (DAT_000171e4 < (uint)(*piVar8 - *(int *)(param_1 + 0x28))) {
            *(int *)(param_1 + 0x28) = iVar10;
LAB_0001709a:
            iVar3 = 0xb;
          }
        }
      }
      else {
        uVar11 = (uint)*param_1;
      }
      if ((((int)(uVar11 << 0x1e) < 0) && (param_1[0xc] == 0)) &&
         ((param_1[2] == 0 && (DAT_000171e8 <= (uint)(*piVar8 - *(int *)(param_1 + 0x14)))))) {
        param_1[0x18] = 0;
        param_1[0x19] = 0;
        param_1[0x1a] = 0;
        param_1[0x1b] = 0;
        param_1[0xf] = 0;
        iVar3 = 7;
        param_1[2] = 1;
        goto LAB_00016e66;
      }
      if (param_2 != 0 || iVar3 != 0) goto LAB_00016e66;
      if ((param_1[4] != 0) && (uVar6 < (uint)(*piVar8 - *(int *)(param_1 + 0x24)))) {
        param_1[4] = 0;
        iVar3 = 8;
        goto LAB_00016e66;
      }
      if ((param_1[5] != 0) && (uVar6 < (uint)(*piVar8 - *(int *)(param_1 + 0x28)))) {
        param_1[5] = 0;
        iVar3 = 9;
        goto LAB_00016e66;
      }
      if ((param_1[0xf] & 1) != 0) {
        iVar3 = 0;
        if (DAT_000171d8 < (uint)(*piVar8 - *(int *)(param_1 + 0x18))) {
          param_1[0xf] = 0;
          FUN_000010bc(param_1,0x40);
          iVar3 = 5;
        }
        goto LAB_00016e66;
      }
    }
  }
  else if ((((*param_1 & 0xc) == 0xc) && (param_1[0x11] == 0)) &&
          (DAT_0001707c <= (uint)(*DAT_00017064 - *(int *)(param_1 + 0x2c)))) {
    param_1[0x11] = 1;
    iVar3 = 0xd;
    goto LAB_00016e66;
  }
  iVar3 = 0;
LAB_00016e66:
  return CONCAT44(param_2,iVar3);
}


