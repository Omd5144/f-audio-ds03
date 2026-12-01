/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000d6c0  entry: 0x0000d6c0
 * Size: 830 bytes   Signature: undefined FUN_0000d6c0(void)
 */

/* WARNING: Removing unreachable block (ram,0x0000d9ac) */
/* WARNING: Removing unreachable block (ram,0x0000d9da) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000d6c0(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  undefined4 local_9c;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_88;
  undefined4 local_84;
  undefined4 local_80;
  undefined4 local_7c;
  undefined4 local_78;
  undefined4 local_74;
  undefined4 local_70;
  undefined4 local_6c;
  undefined4 local_68;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  byte local_2d;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  uint local_14;
  uint local_10;
  uint local_c;
  
  local_14 = param_3;
  local_10 = param_2;
  local_c = param_1;
  FUN_00018e44(s_flex_io_init____d__d__d__d_0001c582,param_1,param_2,param_3,
               (_DAT_401bc000 & 0xfffff) >> 0x13);
  FUN_000030d0(local_c);
  FUN_00003f48(0x300);
  _DAT_401b0008 = 0x40000000;
  _DAT_401b0030 = 0;
  _DAT_401b0020 = 0;
  local_1c = 0;
  local_2c = 0;
  local_24 = 0x11;
  local_28 = 0x300;
  local_20 = 0x200;
  local_18 = 0x10000;
  FUN_00005668(0x401b0000,0,&local_2c);
  local_2d = (int)local_10 < 0x2b1100;
  if (((bool)local_2d) && (-1 < (int)(local_14 * 0x40000000))) {
    local_34 = 0;
    local_4c = 0x22;
    local_48 = 0x30000;
    local_44 = 0xc;
    local_40 = 0x301;
    local_38 = 0;
    local_3c = 0x10000;
    FUN_000056f0(0x401b0000,1,&local_4c);
  }
  else {
    local_54 = 0;
    local_64 = 0;
    local_5c = 0xc;
    local_60 = 0x300;
    local_58 = 0x200;
    local_50 = 0x10000;
    FUN_00005668(0x401b0000,2,&local_64);
  }
  local_68 = 0;
  local_80 = 1;
  local_78 = 0x12;
  local_7c = 0x30101;
  local_74 = 0x100;
  local_6c = 1;
  local_70 = 0x20000;
  FUN_000056f0(0x401b0000,0,&local_80);
  local_84 = 0;
  local_9c = 1;
  local_94 = 0xd;
  local_98 = 0x30101;
  local_90 = 0x100;
  local_88 = 0;
  local_8c = 0x20000;
  FUN_000056f0(0x401b0000,2,&local_9c);
  if ((local_2d & 1) == 0) {
    local_c = local_c / local_10;
  }
  else {
    if (-1 < (int)(local_14 * 0x40000000)) {
      _DAT_401b0504 = local_c / local_10 - 1;
    }
    local_c = local_c / local_10 >> 6;
  }
  _DAT_401b0500 = local_c - 1 & 0xffff | 0x3f00;
  _DAT_401b0508 = 0x3f00;
  uVar1 = _DAT_401b0008 | 4;
  if ((local_14 & 1) != 0) {
    uVar1 = _DAT_401b0008 | 5;
    if ((local_2d & 1) == 0) {
      _DAT_401b0010 = 5;
      _DAT_401b0208 = 0x55555555;
      _DAT_401b0200 = 0x55555555;
    }
    else {
      _DAT_401b0010 = 1;
      _DAT_401b0280 = 0xffffffff;
    }
  }
  _DAT_401b0008 = uVar1;
  return;
}


