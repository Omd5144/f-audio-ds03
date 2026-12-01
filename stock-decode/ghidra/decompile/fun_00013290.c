/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00013290  entry: 0x00013290
 * Size: 1836 bytes   Signature: undefined FUN_00013290(void)
 */

undefined4
FUN_00013290(undefined4 param_1,int param_2,undefined1 *param_3,undefined4 param_4,int param_5)

{
  bool bVar1;
  undefined1 uVar2;
  byte bVar3;
  int iVar4;
  int local_11c;
  undefined4 local_114;
  undefined4 local_110;
  undefined1 local_10c;
  byte local_10a;
  byte local_109;
  byte *local_108;
  undefined4 local_104;
  uint local_100;
  undefined1 local_fc;
  byte *local_f8;
  byte local_f4 [16];
  undefined4 local_e4;
  uint3 local_e0;
  undefined1 uStack_dd;
  undefined4 local_dc;
  byte *local_d8;
  byte *local_d4;
  undefined4 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined1 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  undefined1 local_b8;
  int local_b4;
  undefined4 local_b0;
  uint3 local_ac;
  undefined1 uStack_a9;
  undefined1 local_a8;
  int local_a4;
  uint local_a0;
  int local_9c;
  uint local_98;
  int iStack_68;
  undefined1 auStack_64 [52];
  int local_30;
  undefined4 local_2c;
  int local_28;
  uint local_24;
  uint local_20;
  undefined4 local_1c;
  undefined1 *local_18;
  int local_14;
  undefined4 local_10;
  
  local_24 = 0;
  local_28 = 0;
  local_2c = 0;
  local_20 = 9;
  bVar1 = (*(byte *)(param_2 + 0x31) & 1) == 0;
  if (bVar1) {
    *param_3 = 0xff;
  }
  else {
    local_20 = 0x22;
  }
  local_98 = (uint)!bVar1;
  local_20 = local_20 + 9;
  local_98 = local_98 + 1;
  local_9c = 0;
  local_1c = param_4;
  local_18 = param_3;
  local_14 = param_2;
  local_10 = param_1;
  if (*(char *)(param_2 + 0x16) != '\0') {
    if ((((*(byte *)(param_2 + 0x31) >> 3 & 1) == 0) && ((*(byte *)(param_2 + 0x31) >> 4 & 1) == 0))
       && ((*(byte *)(param_2 + 0x31) >> 5 & 1) == 0)) {
      FUN_00018e44(s_ADC2_config_playback_no_alt_foun_0001c45f);
      return 0;
    }
    local_30 = FUN_000099e8(*(uint *)(param_2 + 0x10) & 0x36,auStack_64);
    if (local_30 == 0) {
      FUN_00018e44(s_ADC2_playback_sample_rate_error__0001c4a5);
      return 0;
    }
    local_9c = local_9c + 1;
  }
  local_98 = local_98 + local_9c;
  local_24 = local_9c + 8;
  if (*(char *)(local_14 + 0x16) != '\0') {
    local_24 = local_9c + 0x14;
    if (((*(char *)(local_14 + 0x31) < '\0') || ((*(byte *)(local_14 + 0x32) >> 1 & 1) != 0)) ||
       (((*(byte *)(local_14 + 0x32) & 1) != 0 || ((*(byte *)(local_14 + 0x32) >> 2 & 1) != 0)))) {
      local_24 = *(byte *)(local_14 + 0x16) + local_24 + 8;
    }
    local_24 = local_24 + 9;
  }
  local_20 = local_20 + local_24;
  if (*(char *)(local_14 + 0x16) != '\0') {
    local_28 = local_30 * 3 + 0x28;
    if (*(char *)(local_14 + 0x17) != '\0') {
      iVar4 = 7;
      if (*(char *)(local_14 + 0x17) == '\x01') {
        iVar4 = 9;
      }
      local_28 = local_28 + iVar4;
    }
    local_a0 = (uint)((*(byte *)(local_14 + 0x31) >> 3 & 1) != 0);
    if ((*(byte *)(local_14 + 0x31) >> 4 & 1) != 0) {
      local_a0 = local_a0 + 1;
    }
    if ((*(byte *)(local_14 + 0x31) >> 5 & 1) != 0) {
      local_a0 = local_a0 + 1;
    }
    local_20 = local_a0 * local_28 + local_20 + 9;
  }
  local_a4 = param_5;
  local_a8 = 0;
  _local_ac = 0;
  local_b0 = 0x209;
  FUN_00010ed0((int)&local_b0 + 2,local_20 & 0xffff);
  local_ac = (uint3)CONCAT11((char)local_1c,(char)local_98);
  if (*(char *)(local_14 + 0x14) == '\0') {
    _local_ac = CONCAT13(0xc0,local_ac);
  }
  else {
    _local_ac = CONCAT13(*(undefined1 *)(local_14 + 0x14),local_ac);
  }
  local_a8 = 0x32;
  FUN_00010e70(local_a4,&local_b0,9);
  local_a4 = local_a4 + 9;
  local_b4 = 0;
  if ((*(byte *)(local_14 + 0x31) & 1) != 0) {
    local_b4 = 1;
    local_a4 = FUN_0000c850(local_14,local_18,local_a4);
  }
  uVar2 = (undefined1)local_b4;
  local_18[1] = uVar2;
  iVar4 = local_b4 + 1;
  if (*(char *)(local_14 + 0x16) != '\0') {
    local_18[2] = (char)(local_b4 + 1);
    iVar4 = local_b4 + 2;
  }
  local_b4 = iVar4;
  local_c0 = (uint)CONCAT12(uVar2,0x409);
  local_bc = 0x10100;
  local_b8 = 0;
  FUN_00010e70(local_a4,&local_c0,local_c0 & 0xff);
  local_a4 = local_a4 + (local_c0 & 0xff);
  local_c4 = 0;
  local_c8 = 0;
  local_cc = 0;
  local_d4 = (byte *)&local_d0;
  local_d0 = (uint)CONCAT11(1,(char)local_9c + '\b');
  FUN_00010ed0((int)&local_d0 + 3,0x100);
  FUN_00010ed0(local_d4 + 5,local_24 & 0xffff);
  local_d4[7] = (byte)local_9c;
  local_d8 = local_d4 + 8;
  if (*(char *)(local_14 + 0x16) != '\0') {
    local_d8 = local_d4 + 9;
    local_d4[8] = local_18[2];
  }
  FUN_00010e70(local_a4,local_d4,*local_d4);
  local_a4 = local_a4 + (uint)*local_d4;
  if (*(char *)(local_14 + 0x16) != '\0') {
    local_dc = 0;
    _local_e0 = 0;
    local_f4[0xc] = 0;
    local_f4[0xd] = 0;
    local_f4[0xe] = 0;
    local_f4[0xf] = 0;
    local_f4[8] = 0;
    local_f4[9] = 0;
    local_f4[10] = 0;
    local_f4[0xb] = 0;
    local_f4[4] = 0;
    local_f4[5] = 0;
    local_f4[6] = 0;
    local_f4[7] = 0;
    local_f4[0] = 0;
    local_f4[1] = 0;
    local_f4[2] = 0;
    local_f4[3] = 0;
    local_f8 = local_f4;
    local_fc = 0;
    local_100 = 0;
    local_104 = 0;
    local_e4 = CONCAT13(*(undefined1 *)(local_14 + 0x2c),0x2240c);
    FUN_00010ed0(&local_e0,0x101);
    local_e0 = (uint3)(ushort)local_e0;
    _local_e0 = CONCAT13(*(undefined1 *)(local_14 + 0x16),local_e0);
    FUN_00010ed0(&local_dc,(&DAT_0001b604)[*(byte *)(local_14 + 0x16)]);
    local_dc = CONCAT13(*(undefined1 *)(local_14 + 0x28),
                        CONCAT12(*(undefined1 *)(local_14 + 0x26),(undefined2)local_dc));
    FUN_00010e70(local_a4,&local_e4,local_e4 & 0xff);
    local_a4 = local_a4 + (local_e4 & 0xff);
    if (((*(char *)(local_14 + 0x31) < '\0') || ((*(byte *)(local_14 + 0x32) >> 1 & 1) != 0)) ||
       (((*(byte *)(local_14 + 0x32) & 1) != 0 || ((*(byte *)(local_14 + 0x32) >> 2 & 1) != 0)))) {
      *local_f8 = *(char *)(local_14 + 0x16) + 8;
      local_f8[1] = 0x24;
      local_f8[2] = 6;
      local_f8[3] = *(byte *)(local_14 + 0x2e);
      local_f8[4] = *(byte *)(local_14 + 0x2c);
      local_f8[5] = 1;
      bVar3 = -(char)((int)((uint)*(byte *)(local_14 + 0x32) << 0x1e) >> 0x1f);
      if (*(char *)(local_14 + 0x31) < '\0') {
        bVar3 = bVar3 + 2;
      }
      local_108 = local_f8 + 7;
      local_f8[6] = bVar3;
      local_10a = (byte)((*(byte *)(local_14 + 0x32) & 7) >> 2) |
                  (byte)((*(byte *)(local_14 + 0x32) & 1) << 1);
      for (local_109 = 0; local_109 < *(byte *)(local_14 + 0x16); local_109 = local_109 + 1) {
        *local_108 = local_10a;
        local_108 = local_108 + 1;
      }
      *local_108 = 0;
      FUN_00010e70(local_a4,local_f8,*local_f8);
      local_a4 = local_a4 + (uint)*local_f8;
    }
    local_104 = CONCAT13(*(undefined1 *)(local_14 + 0x2d),0x32409);
    FUN_00010ed0(&local_100,0x302);
    if (*local_f8 == 0) {
      uVar2 = *(undefined1 *)(local_14 + 0x2c);
    }
    else {
      uVar2 = *(undefined1 *)(local_14 + 0x2e);
    }
    local_100 = CONCAT13(uVar2,(int3)local_100) & 0xff00ffff;
    local_fc = 0;
    FUN_00010e70(local_a4,&local_104,local_104 & 0xff);
    local_a4 = local_a4 + (local_104 & 0xff);
  }
  if (*(char *)(local_14 + 0x16) != '\0') {
    local_114 = (uint)CONCAT12(local_18[2],0x409);
    local_110 = 0x20100;
    local_10c = 0;
    FUN_00010e70(local_a4,&local_114,local_114 & 0xff);
    local_a4 = local_a4 + (local_114 & 0xff);
    local_11c = 0;
    if ((*(byte *)(local_14 + 0x31) >> 3 & 1) != 0) {
      local_11c = (uint)*(byte *)(local_14 + 0x16) << 1;
    }
    if ((*(byte *)(local_14 + 0x31) >> 4 & 1) != 0) {
      local_11c = (uint)*(byte *)(local_14 + 0x16) * 3;
    }
    if ((*(byte *)(local_14 + 0x31) >> 5 & 1) != 0) {
      local_11c = (uint)*(byte *)(local_14 + 0x16) << 2;
    }
    *(ushort *)(local_18 + 10) =
         ((short)((local_11c * *(int *)(auStack_64 + local_30 * 4 + -4)) / 1000) + 7U & 0xfff8) +
         (short)local_11c;
    local_18[7] = 0;
    if (*(char *)(local_14 + 0x17) == '\x01') {
      local_18[7] = 3;
    }
    uVar2 = 1;
    if (*(char *)(local_14 + 0x17) != '\0') {
      uVar2 = 2;
    }
    local_110 = CONCAT31(local_110._1_3_,uVar2);
    if ((*(byte *)(local_14 + 0x31) >> 3 & 1) != 0) {
      local_a4 = FUN_0000a428(local_10,local_14,local_18,local_a4,&local_114,0x10,local_30,
                              auStack_64);
    }
    if ((*(byte *)(local_14 + 0x31) >> 4 & 1) != 0) {
      local_a4 = FUN_0000a428(local_10,local_14,local_18,local_a4,&local_114,0x18,local_30,
                              auStack_64);
    }
    if ((*(byte *)(local_14 + 0x31) >> 5 & 1) != 0) {
      FUN_0000a428(local_10,local_14,local_18,local_a4,&local_114,0x20,local_30,auStack_64);
    }
  }
  return 1;
}


