/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00008378  entry: 0x00008378
 * Size: 880 bytes   Signature: undefined FUN_00008378(void)
 */

undefined4 FUN_00008378(int param_1,uint *param_2,uint param_3)

{
  int iVar1;
  uint uVar2;
  uint local_38;
  uint local_30;
  byte local_22;
  byte local_21;
  ushort local_20;
  ushort local_1e;
  uint local_1c;
  undefined4 local_18;
  
  if (param_2 == (uint *)0x0) {
    FUN_0000a408(s_NULL____config_0001bcd5,s_______Device_MIMXRT1052_drivers__0001bca8,0x117);
  }
  if (*param_2 == 0) {
    FUN_0000a408(s_0U_<_config_>baudRate_Bps_0001bd9e,s_______Device_MIMXRT1052_drivers__0001bca8,
                 0x118);
  }
  if (3 < (byte)param_2[2]) {
    FUN_0000a408(s__uint8_t_FSL_FEATURE_LPUART_FIFO_0001bd57,
                 s_______Device_MIMXRT1052_drivers__0001bca8,0x11a);
  }
  if (3 < *(byte *)((int)param_2 + 9)) {
    FUN_0000a408(s__uint8_t_FSL_FEATURE_LPUART_FIFO_0001bd10,
                 s_______Device_MIMXRT1052_drivers__0001bca8,0x11b);
  }
  local_18 = 0;
  local_30 = *param_2;
  local_21 = 0;
  local_1e = 0;
  for (local_22 = 4; local_22 < 0x21; local_22 = local_22 + 1) {
    local_20 = (ushort)(((param_3 * 10) / ((uint)local_22 * *param_2) + 5) / 10);
    if (local_20 == 0) {
      local_20 = 1;
    }
    local_38 = param_3 / ((uint)local_20 * (uint)local_22);
    if (*param_2 < local_38) {
      local_38 = local_38 - *param_2;
    }
    else {
      local_38 = *param_2 - local_38;
    }
    if (local_38 <= local_30) {
      local_30 = local_38;
      local_21 = local_22;
      local_1e = local_20;
    }
  }
  uVar2 = (*param_2 / 100) * 3;
  if (uVar2 < local_30) {
    local_18 = 0x521;
  }
  else {
    iVar1 = FUN_00008318(param_1,uVar2,*param_2 * 0x51eb851f);
    FUN_00002e38((int)*(short *)(&DAT_0001bb00 + iVar1 * 2));
    FUN_000086e8(param_1);
    local_1c = *(uint *)(param_1 + 0x10);
    if ((3 < local_21) && (local_21 < 8)) {
      local_1c = local_1c | 0x20000;
    }
    *(uint *)(param_1 + 0x10) =
         local_1c & 0xe0ffe000 | (uint)local_21 * 0x1000000 - 0x1000000 & 0x1f000000 |
         local_1e & 0x1fff;
    *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) & 0xdfffffff;
    uVar2 = (uint)(byte)param_2[1] | (*(byte *)((int)param_2 + 0xf) & 7) << 8 |
            (*(byte *)((int)param_2 + 0xe) & 1) << 2;
    local_1c = *(uint *)(param_1 + 0x18) & 0xfffff8e8 | uVar2;
    if (*(char *)((int)param_2 + 5) == '\x01') {
      if ((char)param_2[1] == '\0') {
        local_1c = local_1c | 0x800;
      }
      else {
        local_1c = *(uint *)(param_1 + 0x18) & 0xfffff0e8 | uVar2;
      }
    }
    else if ((char)param_2[1] != '\0') {
      local_1c = local_1c | 0x10;
    }
    *(uint *)(param_1 + 0x18) = local_1c;
    *(uint *)(param_1 + 0x10) =
         *(uint *)(param_1 + 0x10) & 0xffffdfff | (*(byte *)((int)param_2 + 7) & 1) << 0xd;
    *(uint *)(param_1 + 0x2c) = (uint)(byte)param_2[2] | (uint)*(byte *)((int)param_2 + 9) << 0x10;
    *(uint *)(param_1 + 0x28) = *(uint *)(param_1 + 0x28) | 0x88;
    *(uint *)(param_1 + 0x28) = *(uint *)(param_1 + 0x28) | 0xc000;
    *(uint *)(param_1 + 0x24) =
         *(uint *)(param_1 + 0x24) |
         ((byte)param_2[3] & 1) << 5 | (*(byte *)((int)param_2 + 0xd) & 1) << 4;
    if ((*(byte *)((int)param_2 + 10) & 1) != 0) {
      *(uint *)(param_1 + 0x24) = *(uint *)(param_1 + 0x24) | 8;
    }
    if ((*(byte *)((int)param_2 + 0xb) & 1) != 0) {
      *(uint *)(param_1 + 0x24) = *(uint *)(param_1 + 0x24) | 1;
    }
    if ((*(byte *)((int)param_2 + 6) & 1) == 0) {
      local_1c = 0xc01fc000;
    }
    else {
      local_1c = 0xe01fc000;
    }
    *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | local_1c;
    local_1c = *(uint *)(param_1 + 0x18);
    if ((param_2[4] & 1) != 0) {
      local_1c = local_1c | 0x80000;
    }
    if ((*(byte *)((int)param_2 + 0x11) & 1) != 0) {
      local_1c = local_1c | 0x40000;
    }
    *(uint *)(param_1 + 0x18) = local_1c;
  }
  return local_18;
}


