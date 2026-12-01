/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00015c40  entry: 0x00015c40
 * Size: 1212 bytes   Signature: undefined FUN_00015c40(void)
 */

void FUN_00015c40(int param_1,char param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  int local_5c;
  undefined4 local_58;
  uint local_54;
  undefined4 local_50;
  uint local_4c;
  undefined4 local_48;
  uint local_44;
  undefined4 local_40;
  uint local_3c;
  undefined1 local_35;
  undefined4 local_34;
  uint local_30;
  undefined1 auStack_2c [4];
  undefined4 local_28;
  uint local_24;
  undefined1 local_1e;
  undefined1 local_1d;
  int local_1c;
  undefined4 local_18;
  undefined4 local_14;
  char local_d;
  int local_c;
  
  local_1c = param_1;
  local_18 = param_4;
  local_14 = param_3;
  local_d = param_2;
  local_c = param_1;
  if (param_2 == -0x80) {
    if (*(int *)(param_1 + 0xfc) == 3) {
      **(undefined1 **)(param_1 + 0xe0) = 3;
      FUN_00016100(param_1);
      *(undefined1 *)(*(int *)(local_c + 0xe0) + 1) = *(undefined1 *)(local_c + 0x103);
      *(char *)(*(int *)(local_c + 0xe0) + 2) = (char)*(undefined2 *)(local_c + 0x102);
      *(char *)(*(int *)(local_c + 0xe0) + 3) = (char)((uint)*(undefined4 *)(local_c + 0x100) >> 8);
      *(char *)(*(int *)(local_c + 0xe0) + 4) = (char)*(undefined4 *)(local_c + 0x100);
      FUN_00015020(local_c,0x81,*(undefined4 *)(local_c + 0xe0),5);
      *(undefined4 *)(local_c + 0xfc) = 4;
      return;
    }
    return;
  }
  if (param_2 != -0x7f) {
    return;
  }
  if (*(int *)(param_1 + 0xfc) != 4) {
    return;
  }
  FUN_0000267c(*(undefined4 *)(param_1 + 0xe0),0,0x41);
  **(undefined1 **)(local_c + 0xe0) = 4;
  iVar1 = *(int *)(local_c + 0xe8);
  if (iVar1 == 0x101) {
    FUN_00016680(local_c);
    return;
  }
  if (iVar1 == 0x202) {
LAB_00015e5e:
    FUN_00016800(local_c,0x128a8a12);
    return;
  }
  if (iVar1 == 0x404) {
    FUN_00016800(local_c,0x88888888);
    return;
  }
  if (iVar1 != 0x505) {
    if (iVar1 == 0xa0a) goto LAB_00015e5e;
    if (iVar1 != 0xc0c) {
      if (iVar1 == 0xa015) {
LAB_00015e86:
        local_24 = *(uint *)(local_c + 0xec) >> 0x1e;
        local_28 = FUN_0000e090(local_24,&local_1e);
        FUN_00010e70(*(int *)(local_c + 0xe0) + 1,&local_28,4);
        *(undefined1 *)(*(int *)(local_c + 0xe0) + 5) = local_1e;
        *(undefined1 *)(*(int *)(local_c + 0xe0) + 6) = local_1d;
        FUN_00015020(local_c,0x81,*(undefined4 *)(local_c + 0xe0),0x41);
        *(undefined4 *)(local_c + 0xfc) = 0;
        return;
      }
      if (iVar1 != 0xa025) {
        if (iVar1 == 0xa115) goto LAB_00015e86;
        if (iVar1 != 0xa125) {
          if (iVar1 == 0xa215) {
            local_44 = *(uint *)(local_c + 0xec) >> 0x1e;
            local_48 = FUN_0000e230(local_44,*(undefined1 *)(local_c + 0xec),
                                    *(int *)(local_c + 0xe0) + 5);
            FUN_00010e70(*(int *)(local_c + 0xe0) + 1,&local_48,4);
            FUN_00015020(local_c,0x81,*(undefined4 *)(local_c + 0xe0),0x41);
            *(undefined4 *)(local_c + 0xfc) = 0;
            return;
          }
          if (iVar1 == 0xa225) {
            local_3c = *(uint *)(local_c + 0xec) >> 0x1e;
            local_40 = FUN_0000dc88(local_3c,*(undefined1 *)(local_c + 0xec),&local_35);
            FUN_00010e70(*(int *)(local_c + 0xe0) + 1,&local_40,4);
            *(undefined1 *)(*(int *)(local_c + 0xe0) + 5) = local_35;
            FUN_00015020(local_c,0x81,*(undefined4 *)(local_c + 0xe0),0x41);
            *(undefined4 *)(local_c + 0xfc) = 0;
            return;
          }
          if ((iVar1 != 0xa315) && (iVar1 != 0xa325)) {
            if (iVar1 == 0xa425) goto LAB_00015edc;
            if ((iVar1 != 0xa515) && (iVar1 != 0xa525)) {
              if (iVar1 == 0xa615) {
LAB_0001604c:
                if (*(int *)(local_c + 0x110) == 0) {
                  return;
                }
                local_5c = *(int *)(local_c + 0x110);
                if (0x40 < local_5c) {
                  local_5c = 0x40;
                }
                FUN_00010e70(*(int *)(local_c + 0xe0) + 1,
                             *(int *)(local_c + 0xe4) + *(int *)(local_c + 0x118),local_5c);
                if (local_5c < 0x40) {
                  FUN_0000267c(*(int *)(local_c + 0xe0) + local_5c + 1,0,0x40 - local_5c);
                }
                FUN_00015020(local_c,0x81,*(undefined4 *)(local_c + 0xe0),0x41);
                *(int *)(local_c + 0x118) = *(int *)(local_c + 0x118) + local_5c;
                *(int *)(local_c + 0x110) = *(int *)(local_c + 0x110) - local_5c;
                if (*(int *)(local_c + 0x110) < 1) {
                  *(undefined4 *)(local_c + 0xfc) = 0;
                  return;
                }
                return;
              }
              if (iVar1 != 0xa625) {
                if (iVar1 == 0xa715) {
                  local_4c = *(uint *)(local_c + 0xec) >> 0x1e;
                  local_50 = FUN_0000e290(local_4c,*(undefined1 *)(local_c + 0xec),
                                          *(undefined1 *)(local_c + 0xf8));
                  FUN_00010e70(*(int *)(local_c + 0xe0) + 1,&local_50,4);
                  FUN_00015020(local_c,0x81,*(undefined4 *)(local_c + 0xe0),0x41);
                  *(undefined4 *)(local_c + 0xfc) = 0;
                  return;
                }
                if (iVar1 == 0xa725) goto LAB_0001604c;
                if ((iVar1 != 0xa815) && (iVar1 != 0xa915)) {
                  if (iVar1 == 0xaa15) {
                    local_54 = *(uint *)(local_c + 0xec) >> 0x1e;
                    local_58 = FUN_0000e230(local_54,*(undefined1 *)(local_c + 0xec),
                                            *(int *)(local_c + 0xe0) + 5);
                    FUN_00010e70(*(int *)(local_c + 0xe0) + 1,&local_58,4);
                    FUN_00015020(local_c,0x81,*(undefined4 *)(local_c + 0xe0),0x41);
                    *(undefined4 *)(local_c + 0xfc) = 0;
                    return;
                  }
                  if ((iVar1 != 0xab15) && (iVar1 != 0xaf15)) {
                    *(undefined4 *)(local_c + 0xfc) = 0;
                    return;
                  }
                }
              }
            }
          }
          goto LAB_00015e7a;
        }
      }
LAB_00015edc:
      local_30 = *(uint *)(local_c + 0xec) >> 0x1e;
      local_34 = FUN_0000dcf8(local_30);
      FUN_00010e70(*(int *)(local_c + 0xe0) + 1,&local_34);
      FUN_00010e70(*(int *)(local_c + 0xe0) + 5,auStack_2c,4);
      FUN_00015020(local_c,0x81,*(undefined4 *)(local_c + 0xe0),0x41);
      *(undefined4 *)(local_c + 0xfc) = 0;
      return;
    }
  }
LAB_00015e7a:
  FUN_00016800(local_c,*(undefined4 *)(local_c + 0x108));
  return;
}


