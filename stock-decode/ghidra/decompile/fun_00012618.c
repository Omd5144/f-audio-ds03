/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00012618  entry: 0x00012618
 * Size: 1074 bytes   Signature: undefined FUN_00012618(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00012618(int param_1,byte *param_2,undefined4 param_3)

{
  byte *pbVar1;
  byte bVar2;
  int iVar3;
  undefined4 uVar4;
  undefined1 local_41;
  int local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined2 local_30;
  uint local_2c;
  byte local_25;
  uint local_24;
  byte *local_20;
  undefined4 local_1c;
  undefined4 local_18;
  byte *local_14;
  int local_10;
  undefined4 local_c;
  
  if ((((int)((uint)*param_2 * 0x1000000) < 0) || ((*param_2 & 0x1f) != 1)) ||
     (*(char *)(param_1 + 0xdb) == '\0')) {
    local_c = 0xffffffff;
  }
  else {
    local_20 = *(byte **)(param_1 + 0x148);
    local_25 = 0;
    local_2c = 0;
    local_30 = 0;
    local_34 = 0;
    local_38 = 0;
    local_3c = 0;
    local_40 = 0;
    local_41 = 0;
    local_1c = 1;
    local_18 = param_3;
    local_14 = param_2;
    local_10 = param_1;
    for (local_24 = (uint)*(ushort *)(local_20 + 2); pbVar1 = local_20, 0 < (int)local_24;
        local_24 = local_24 - *pbVar1) {
      if (local_20[1] == 4) {
        if ((local_20[2] == local_14[4]) && (local_20[3] == local_14[2])) {
          local_25 = 1;
          if (*(byte *)(local_10 + (uint)local_20[2] + 0x178) == local_20[3]) {
            return 0;
          }
          if (*(char *)(local_10 + (uint)local_20[2] + 0x178) != -1) {
            FUN_00011eb0(local_10,local_20[2]);
          }
          *(byte *)(local_10 + (uint)pbVar1[2] + 0x178) = pbVar1[3];
        }
        else if ((local_25 & 1) != 0) break;
      }
      else if (local_20[1] == 5) {
        if ((local_25 & 1) != 0) {
          if (local_40 < 2) {
            FUN_00010e70((int)&local_3c + local_40 * 7,local_20,7);
            local_40 = local_40 + 1;
          }
          FUN_000153f8(local_10,local_20);
          if (-1 < (int)((uint)local_20[2] * 0x1000000)) {
            bVar2 = local_20[3] & 0xc;
            if (*(char *)(*(int *)(local_10 + 0xe0) + 0x15) == '\x01') {
              if (bVar2 == 4) {
                *(undefined1 **)(local_10 + 200) = &LAB_00012c48_1;
              }
              else if (bVar2 == 8) {
                *(undefined1 **)(local_10 + 200) = &LAB_00012c40_1;
              }
              else if (bVar2 == 0xc) {
                *(undefined1 **)(local_10 + 200) = &LAB_00012c50_1;
              }
            }
            else if (*(char *)(*(int *)(local_10 + 0xe0) + 0x15) == '\x02') {
              if (bVar2 == 4) {
                *(undefined4 *)(local_10 + 200) = 0x12c61;
              }
              else if (bVar2 == 8) {
                *(undefined1 **)(local_10 + 200) = &LAB_00012c58_1;
              }
              else if (bVar2 == 0xc) {
                *(undefined1 **)(local_10 + 200) = &LAB_00012d08_1;
              }
            }
          }
        }
      }
      else if ((local_20[1] == 0x24) && ((local_25 & 1) != 0)) {
        if (*(char *)(*(int *)(local_10 + 0xe0) + 0x15) == '\x01') {
          if (local_20[2] == 2) {
            local_2c = (uint)local_20[6];
          }
        }
        else if (*(char *)(*(int *)(local_10 + 0xe0) + 0x15) == '\x02') {
          if (local_20[2] == 2) {
            local_2c = (uint)local_20[5];
          }
          else if ((local_20[2] == 1) && (iVar3 = FUN_00010ea8(local_20 + 6), iVar3 == -0x80000000))
          {
            local_41 = 1;
          }
        }
      }
      local_20 = local_20 + *pbVar1;
    }
    if ((local_25 & 1) == 0) {
      local_c = 0xffffffff;
    }
    else {
      if (local_14[4] == *(byte *)(local_10 + 0x13a)) {
        *(char *)(local_10 + 0x172) = (char)local_2c;
        _DAT_402e0148 = _DAT_402e0148 & 0xffffff7f;
        if (local_2c == 0) {
          if (*(char *)(local_10 + 0x13e) != '\0') {
            FUN_00015498(local_10,*(undefined1 *)(*(int *)(local_10 + 0xe0) + 0x1a));
          }
          FUN_00015498(local_10,*(undefined1 *)(*(int *)(local_10 + 0xe0) + 0x19));
        }
        else {
          *(undefined4 *)(local_10 + 0x14c) = 0;
          *(undefined1 *)(local_10 + 0x171) = 0;
          if (*(char *)(local_10 + 0x13e) != '\0') {
            if ((*(short *)(local_10 + 0x168) == 8000) &&
               (1 < *(byte *)(*(int *)(local_10 + 0xe0) + 0x15))) {
              uVar4 = FUN_00002da0(*(undefined4 *)(local_10 + 0x150));
              *(undefined4 *)(local_10 + 0x154) = uVar4;
            }
            else {
              uVar4 = FUN_00002d48(*(undefined4 *)(local_10 + 0x150));
              *(undefined4 *)(local_10 + 0x154) = uVar4;
            }
            **(undefined4 **)(local_10 + 0xf0) = *(undefined4 *)(local_10 + 0x154);
            FUN_00013270(local_10,*(undefined1 *)(*(int *)(local_10 + 0xe0) + 0x1a));
          }
          *(undefined2 *)(local_10 + 0x16c) = (undefined2)local_38;
          FUN_00015020(local_10,local_3c._2_1_,
                       *(undefined4 *)(local_10 + (uint)*(byte *)(local_10 + 0x171) * 4 + 0xf4),
                       *(undefined2 *)(local_10 + 0x16c));
          bVar2 = *(char *)(local_10 + 0x171) + 1;
          *(byte *)(local_10 + 0x171) = bVar2;
          if (0xf < bVar2) {
            *(undefined1 *)(local_10 + 0x171) = 0;
          }
        }
        if (*(int *)(*(int *)(local_10 + 0xe4) + 0x2c) != 0) {
          (**(code **)(*(int *)(local_10 + 0xe4) + 0x2c))
                    (*(undefined4 *)(local_10 + 0x134),*(undefined4 *)(local_10 + 0x150),
                     local_2c & 0xff,local_41);
        }
      }
      local_c = 0;
    }
  }
  return local_c;
}


