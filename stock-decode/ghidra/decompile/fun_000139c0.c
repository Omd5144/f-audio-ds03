/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000139c0  entry: 0x000139c0
 * Size: 2402 bytes   Signature: undefined FUN_000139c0(void)
 */

uint FUN_000139c0(int param_1,int param_2,undefined1 *param_3,undefined4 param_4,int param_5)

{
  bool bVar1;
  int iVar2;
  undefined1 uVar3;
  uint uVar4;
  uint uVar5;
  undefined *puVar6;
  int local_15c;
  undefined4 local_158;
  undefined4 local_154;
  undefined1 local_150;
  uint local_14c;
  int local_148;
  byte local_141;
  byte *local_140;
  uint local_13c;
  undefined4 local_138;
  uint local_134;
  undefined4 local_130;
  byte *local_12c;
  byte local_126 [42];
  undefined4 local_fc;
  uint3 local_f8;
  undefined1 uStack_f5;
  undefined4 local_f4;
  undefined4 local_f0;
  undefined1 local_ec;
  undefined4 local_e8;
  undefined1 local_e4;
  undefined1 uStack_e3;
  undefined1 uStack_e2;
  undefined1 uStack_e1;
  undefined4 local_e0;
  undefined3 local_dc;
  undefined1 uStack_d9;
  undefined4 local_d8;
  undefined4 local_d4;
  undefined1 local_d0;
  undefined4 local_cc;
  undefined4 local_c8;
  undefined1 local_c4;
  undefined4 local_c0;
  undefined4 local_bc;
  int local_b8;
  undefined4 local_b4;
  uint3 local_b0;
  undefined1 uStack_ad;
  undefined1 local_ac;
  int local_a8;
  uint local_a4;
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
  int local_10;
  uint local_c;
  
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
  if ((*(byte *)(param_2 + 0x31) >> 1 & 1) == 0) {
    param_3[4] = 0xff;
  }
  else {
    local_98 = local_98 + 1;
    local_20 = local_20 + 0x17;
  }
  if ((*(byte *)(param_2 + 0x31) >> 2 & 1) == 0) {
    param_3[5] = 0xff;
  }
  else {
    local_98 = local_98 + 1;
    local_20 = local_20 + 0x12;
  }
  local_20 = local_20 + 0x11;
  local_98 = local_98 + 1;
  local_9c = 1;
  local_1c = param_4;
  local_18 = param_3;
  local_14 = param_2;
  local_10 = param_1;
  if (*(char *)(param_2 + 0x16) != '\0') {
    if ((((*(byte *)(param_2 + 0x31) >> 3 & 1) == 0) && ((*(byte *)(param_2 + 0x31) >> 4 & 1) == 0))
       && ((*(byte *)(param_2 + 0x31) >> 5 & 1) == 0)) {
      FUN_00018e44(s_ADC1_config_playback_no_alt_foun_0001c43b);
      return 0;
    }
    local_a0 = *(uint *)(param_2 + 0x10);
    if (param_1 < 2) {
      local_a0 = local_a0 & 0x36;
    }
    local_30 = FUN_000099e8(local_a0,auStack_64);
    if (local_30 == 0) {
      FUN_00018e44(s_ADC1_playback_sample_rate_error__0001c483);
      return 0;
    }
    local_9c = local_9c + 1;
  }
  local_98 = local_9c + local_98 + -1;
  local_24 = 0x19;
  if (*(char *)(local_14 + 0x16) != '\0') {
    local_24 = 0x2a;
    if (((*(char *)(local_14 + 0x31) < '\0') || ((*(byte *)(local_14 + 0x32) >> 1 & 1) != 0)) ||
       (((*(byte *)(local_14 + 0x32) & 1) != 0 || ((*(byte *)(local_14 + 0x32) >> 2 & 1) != 0)))) {
      local_24 = (uint)*(byte *)(local_14 + 0x16) * 4 + 0x34;
    }
    local_24 = local_24 + 0xc;
  }
  local_20 = local_20 + local_24;
  if (*(char *)(local_14 + 0x16) != '\0') {
    local_28 = 0x2e;
    if (*(char *)(local_14 + 0x17) == '\x01') {
      local_28 = 0x35;
    }
    local_a4 = (uint)((*(byte *)(local_14 + 0x31) >> 3 & 1) != 0);
    if ((*(byte *)(local_14 + 0x31) >> 4 & 1) != 0) {
      local_a4 = local_a4 + 1;
    }
    if ((*(byte *)(local_14 + 0x31) >> 5 & 1) != 0) {
      local_a4 = local_a4 + 1;
    }
    if ((*(byte *)(local_14 + 0x31) >> 6 & 1) != 0) {
      local_a4 = local_a4 + 1;
    }
    local_20 = local_a4 * local_28 + local_20 + 9;
  }
  if (param_5 == 0) {
    local_c = local_20;
  }
  else {
    local_a8 = param_5;
    local_ac = 0;
    _local_b0 = 0;
    local_b4 = 0x209;
    FUN_00010ed0((int)&local_b4 + 2,local_20 & 0xffff);
    local_b0 = (uint3)CONCAT11((char)local_1c,(char)local_98);
    if (*(char *)(local_14 + 0x14) == '\0') {
      _local_b0 = CONCAT13(0xc0,local_b0);
    }
    else {
      _local_b0 = CONCAT13(*(undefined1 *)(local_14 + 0x14),local_b0);
    }
    local_ac = 0x32;
    FUN_00010e70(local_a8,&local_b4,9);
    local_a8 = local_a8 + 9;
    local_b8 = 0;
    if ((*(byte *)(local_14 + 0x31) & 1) != 0) {
      local_b8 = 1;
      local_a8 = FUN_0000c850(local_14,local_18,local_a8);
    }
    iVar2 = local_b8;
    if ((*(byte *)(local_14 + 0x31) >> 1 & 1) != 0) {
      local_b8 = local_b8 + 1;
      local_a8 = FUN_0000c948(local_14,local_18,local_a8,iVar2,local_10);
    }
    local_c0 = CONCAT13((char)local_9c,CONCAT12((char)local_b8,0xb08));
    local_bc = 0x200001;
    FUN_00010e70(local_a8,&local_c0,8);
    local_a8 = local_a8 + (local_c0 & 0xff);
    uVar3 = (undefined1)local_b8;
    local_18[1] = uVar3;
    iVar2 = local_b8 + 1;
    if (*(char *)(local_14 + 0x16) != '\0') {
      local_18[2] = (char)(local_b8 + 1);
      iVar2 = local_b8 + 2;
    }
    local_b8 = iVar2;
    if ((*(byte *)(local_14 + 0x31) >> 2 & 1) != 0) {
      local_18[5] = (char)local_b8;
      local_b8 = local_b8 + 1;
    }
    local_cc = (uint)CONCAT12(uVar3,0x409);
    local_c8 = 0x20010100;
    local_c4 = *(undefined1 *)(local_14 + 0x23);
    FUN_00010e70(local_a8,&local_cc,local_cc & 0xff);
    local_a8 = local_a8 + (local_cc & 0xff);
    local_d4 = 0;
    local_d8 = 0x12409;
    local_d0 = 0;
    FUN_00010ed0((int)&local_d8 + 3,0x200);
    local_d4._0_2_ = CONCAT11(8,(undefined1)local_d4);
    FUN_00010ed0((int)&local_d4 + 2,local_24 & 0xffff);
    local_d0 = 0;
    FUN_00010e70(local_a8,&local_d8,local_d8 & 0xff);
    local_a8 = local_a8 + (local_d8 & 0xff);
    local_e0 = CONCAT13(*(undefined1 *)(local_14 + 0x2f),0xa2408);
    _local_dc = CONCAT13(*(undefined1 *)(local_14 + 0x27),0x703);
    FUN_00010e70(local_a8,&local_e0,8);
    local_a8 = local_a8 + (local_e0 & 0xff);
    local_e8 = CONCAT13(*(undefined1 *)(local_14 + 0x30),0xb2408);
    _local_e4 = CONCAT13(*(undefined1 *)(local_14 + 0x25),
                         CONCAT12(3,CONCAT11(*(undefined1 *)(local_14 + 0x2f),1)));
    FUN_00010e70(local_a8,&local_e8,8);
    local_a8 = local_a8 + (local_e8 & 0xff);
    if (*(char *)(local_14 + 0x16) != '\0') {
      local_ec = 0;
      local_f0 = 0;
      local_f4 = 0;
      _local_f8 = 0;
      local_fc = 0;
      FUN_00002678(local_126,0x2a);
      local_130 = 0;
      local_134 = 0;
      local_138 = 0;
      local_fc = CONCAT13(*(undefined1 *)(local_14 + 0x2c),0x22411);
      local_12c = local_126;
      FUN_00010ed0(&local_f8,0x101);
      local_f8 = (uint3)(ushort)local_f8;
      _local_f8 = CONCAT13(*(undefined1 *)(local_14 + 0x30),local_f8);
      local_13c = (uint)*(byte *)(local_14 + 0x16);
      local_f4 = CONCAT31(local_f4._1_3_,*(byte *)(local_14 + 0x16));
      FUN_00010ef0((int)&local_f4 + 1,(&DAT_0001b604)[local_13c]);
      local_f0._0_2_ = CONCAT11(*(undefined1 *)(local_14 + 0x26),(undefined1)local_f0);
      FUN_00010ed0((int)&local_f0 + 2,0);
      local_ec = *(undefined1 *)(local_14 + 0x28);
      FUN_00010e70(local_a8,&local_fc,local_fc & 0xff);
      local_a8 = local_a8 + (local_fc & 0xff);
      if (((*(char *)(local_14 + 0x31) < '\0') || ((*(byte *)(local_14 + 0x32) >> 1 & 1) != 0)) ||
         (((*(byte *)(local_14 + 0x32) & 1) != 0 || ((*(byte *)(local_14 + 0x32) >> 2 & 1) != 0))))
      {
        *local_12c = *(char *)(local_14 + 0x16) * '\x04' + 10;
        local_12c[1] = 0x24;
        local_12c[2] = 6;
        local_12c[3] = *(byte *)(local_14 + 0x2e);
        local_12c[4] = *(byte *)(local_14 + 0x2c);
        local_140 = local_12c + 5;
        local_148 = 0;
        if ((int)((uint)*(byte *)(local_14 + 0x32) << 0x1e) < 0) {
          local_148 = 3;
        }
        if (*(char *)(local_14 + 0x31) < '\0') {
          local_148 = local_148 + 0xc;
        }
        FUN_00010e70(local_140,&local_148,4);
        uVar5 = (uint)*(byte *)(local_14 + 0x32);
        uVar4 = 0;
        if ((int)(uVar5 << 0x1d) < 0) {
          uVar4 = 3;
        }
        local_14c = uVar4 | (uVar5 & 1) << 2 | (uVar5 & 1) << 3;
        for (local_141 = 0; local_140 = local_140 + 4, (int)(uint)local_141 < (int)local_13c;
            local_141 = local_141 + 1) {
          FUN_00010e70(local_140,&local_14c,4);
        }
        *local_140 = 0;
        FUN_00010e70(local_a8,local_12c,*local_12c);
        local_a8 = local_a8 + (uint)*local_12c;
      }
      local_138 = CONCAT13(*(undefined1 *)(local_14 + 0x2d),0x3240c);
      FUN_00010ed0(&local_134,0x301);
      if (*local_12c == 0) {
        uVar3 = *(undefined1 *)(local_14 + 0x2c);
      }
      else {
        uVar3 = *(undefined1 *)(local_14 + 0x2e);
      }
      local_134 = CONCAT13(uVar3,(int3)local_134) & 0xff00ffff;
      local_130 = CONCAT31(local_130._1_3_,*(undefined1 *)(local_14 + 0x30));
      FUN_00010ed0((int)&local_130 + 1);
      local_130 = local_130 & 0xffffff;
      FUN_00010e70(local_a8,&local_138,local_138 & 0xff);
      local_a8 = local_a8 + (local_138 & 0xff);
    }
    if (*(char *)(local_14 + 0x16) != '\0') {
      local_158 = (uint)CONCAT12(local_18[2],0x409);
      local_154 = 0x20020100;
      local_150 = *(undefined1 *)(local_14 + 0x24);
      FUN_00010e70(local_a8,&local_158,local_158 & 0xff);
      local_a8 = local_a8 + (local_158 & 0xff);
      local_15c = 0;
      if ((*(byte *)(local_14 + 0x31) >> 3 & 1) != 0) {
        local_15c = (uint)*(byte *)(local_14 + 0x16) << 1;
      }
      if ((*(byte *)(local_14 + 0x31) >> 4 & 1) != 0) {
        local_15c = (uint)*(byte *)(local_14 + 0x16) * 3;
      }
      if (((*(byte *)(local_14 + 0x31) >> 5 & 1) != 0) ||
         ((*(byte *)(local_14 + 0x31) >> 6 & 1) != 0)) {
        local_15c = (uint)*(byte *)(local_14 + 0x16) << 2;
      }
      puVar6 = &DAT_00001f40;
      if (local_10 < 2) {
        puVar6 = (undefined *)0x3e8;
      }
      *(ushort *)(local_18 + 10) =
           ((short)((local_15c * *(int *)(auStack_64 + local_30 * 4 + -4)) / (int)puVar6) + 7U &
           0xfff8) + (short)local_15c;
      local_18[7] = (*(char *)(local_14 + 0x17) == '\x01') << 2;
      uVar3 = 1;
      if (*(char *)(local_14 + 0x17) == '\x01') {
        uVar3 = 2;
      }
      local_154 = CONCAT31(local_154._1_3_,uVar3);
      if ((*(byte *)(local_14 + 0x31) >> 3 & 1) != 0) {
        local_a8 = FUN_0000a700(local_14,local_18,local_a8,&local_158,0x10,1);
      }
      if ((*(byte *)(local_14 + 0x31) >> 4 & 1) != 0) {
        local_a8 = FUN_0000a700(local_14,local_18,local_a8,&local_158,0x18,1);
      }
      if ((*(byte *)(local_14 + 0x31) >> 5 & 1) != 0) {
        local_a8 = FUN_0000a700(local_14,local_18,local_a8,&local_158,0x20,1);
      }
      if ((*(byte *)(local_14 + 0x31) >> 6 & 1) != 0) {
        local_a8 = FUN_0000a700(local_14,local_18,local_a8,&local_158,0x20,0x80000000);
      }
    }
    if ((*(byte *)(local_14 + 0x31) >> 2 & 1) != 0) {
      FUN_0000a928(local_14,local_18,local_a8);
    }
    local_c = local_20;
  }
  return local_c;
}


