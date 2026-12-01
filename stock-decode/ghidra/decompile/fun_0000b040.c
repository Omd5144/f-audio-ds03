/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000b040  entry: 0x0000b040
 * Size: 1398 bytes   Signature: undefined FUN_0000b040(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

undefined1 FUN_0000b040(void)

{
  int iVar1;
  uint local_68;
  uint local_64;
  uint local_60;
  uint local_5c;
  undefined1 auStack_55 [33];
  uint local_34;
  undefined1 auStack_2d [34];
  byte local_b;
  byte local_a;
  undefined1 local_9;
  
  FUN_0000c4d8();
  FUN_0000bf80(1);
  FUN_000188a0();
  FUN_0000bf80();
  FUN_000188a0(2);
  FUN_0000bf80(1);
  FUN_0000d0b0(10);
  FUN_0000bf80(0);
  FUN_000188a0(100);
  local_a = 0;
  iVar1 = FUN_0000d238(0x40,&local_a);
  if (iVar1 == 0) {
    FUN_00018e44(s_ESS_reg_64___0x_X_0001c1a6,local_a);
    local_b = local_a & 0xfc;
    if (local_b == 0x40) {
      _DAT_200002dc = &DAT_00009018;
      FUN_00018e44(s_CODEC_ESS9018Q2C_0001c113);
    }
    else if (local_b == 0x70) {
      FUN_00018e44(s_CODEC_ESS9038Q2M_0001c14b);
      _DAT_200002dc = &LAB_00009038;
    }
    else if (local_b == 0xa8) {
      FUN_00018e44(s_CODEC_ES9038PRO_0001c171);
    }
    else if (local_b == 0xc0) {
      _DAT_200002dc = &LAB_00009118;
      FUN_00018e44(s_CODEC_ESS9118EC_0001c126);
    }
    else if ((local_b == 0xd0) || (local_b == 0xd4)) {
      FUN_00018e44(s_CODEC_ES9218P_0001c196);
      _DAT_200002dc = &LAB_00009218;
    }
    else if ((local_a & 0x1c) == 4) {
      _DAT_200002dc = &DAT_00009028;
      FUN_00018e44(s_CODEC_ESS9028Q2M_0001c138);
    }
    if (_DAT_200002dc == (undefined *)0x0) {
      iVar1 = FUN_0000d238(0xe1,&local_a);
      if (iVar1 == 0) {
        if ((local_a == 0x50) || (local_a == 0x52)) {
          _DAT_200002dc = &LAB_00009038_1;
          FUN_00018e44(s_CODEC_ESS9039PRO_0001c183);
        }
        else if (local_a == 99) {
          _DAT_200002dc = (undefined *)0x90391;
          FUN_00018e44(s_CODEC_ESS9039Q2M_0001c15e);
        }
      }
      if (_DAT_200002dc == (undefined *)0x0) {
        return 0;
      }
    }
    if (_DAT_200002dc == &LAB_00009118) {
      FUN_00002642(auStack_2d,&DAT_00019764);
      FUN_00002642(&DAT_2000032e,auStack_2d,0x22);
      for (local_34 = 1; (int)local_34 < 0x22; local_34 = local_34 + 1) {
        FUN_0000d258(local_34 & 0xff,(&DAT_2000032e)[local_34]);
        FUN_000188a0(5);
      }
    }
    else if (_DAT_200002dc == &LAB_00009218) {
      FUN_00002642(auStack_55,&DAT_00019786);
      FUN_00002642(&DAT_2000032e,auStack_55,0x21);
      for (local_5c = 1; (int)local_5c < 0x22; local_5c = local_5c + 1) {
        FUN_0000d258(local_5c & 0xff,(&DAT_2000032e)[local_5c]);
        FUN_000188a0(5);
      }
    }
    else if (_DAT_200002dc == &DAT_00009018) {
      for (local_60 = 0; (int)local_60 < 0x2b; local_60 = local_60 + 1) {
        FUN_0000d238(local_60 & 0xff,&DAT_2000032e + local_60);
      }
      DAT_2000032f = 0x84;
      DAT_20000335 = 0xa0;
      DAT_2000033d = 0x40;
      DAT_2000033e = 0x40;
      DAT_20000333 = DAT_20000333 | 0x80;
      DAT_2000033b = 0;
      DAT_2000033c = 0x6a;
      DAT_20000358 = 0x60;
      FUN_0000d258(7,0xa0);
      FUN_0000d258(1,DAT_2000032f);
      FUN_0000d258(5,DAT_20000333);
      FUN_0000d258(0xd,DAT_2000033b);
      FUN_0000d258(0xe,DAT_2000033c);
      FUN_0000d258(0x2a,DAT_20000358);
    }
    else if ((_DAT_200002dc == &DAT_00009028) || (_DAT_200002dc == &LAB_00009038)) {
      for (local_64 = 0; (int)local_64 < 0x2e; local_64 = local_64 + 1) {
        FUN_0000d238(local_64 & 0xff,&DAT_2000032e + local_64);
      }
    }
    if ((_DAT_200002dc == &LAB_00009038_1) || (_DAT_200002dc == (undefined *)0x90391)) {
      FUN_0000d258(0,0x80);
      FUN_000188a0();
      FUN_0000d258(0,2);
      FUN_000188a0(10);
      for (local_68 = 0; (int)local_68 < 0x80; local_68 = local_68 + 1) {
        FUN_0000d238(local_68 & 0xff,&DAT_2000032e + local_68);
      }
      if ((DAT_20000369 & 0xf) != 1) {
        DAT_20000369 = (DAT_20000369 & 0xf0) + 1;
        FUN_0000d258(0x3b,DAT_20000369);
      }
      if (_DAT_200002dc == (undefined *)0x90391) {
        DAT_20000368 = DAT_20000368 | 0x40;
        FUN_0000d258(0x3a,DAT_20000368);
      }
    }
    if (_DAT_200002dc == &DAT_00009028) {
      DAT_2000032f = 0x84;
      DAT_20000333 = DAT_20000333 | 0x80;
      DAT_20000335 = 0x80;
      DAT_20000336 = 0x8f;
      DAT_2000033b = 0;
      DAT_2000033c = 0x6a;
      FUN_0000d258(7,0x80);
      FUN_0000d258(1,DAT_2000032f);
      FUN_0000d258(8,DAT_20000336);
      FUN_0000d258(5,DAT_20000333);
      FUN_0000d258(0xd,DAT_2000033b);
      FUN_0000d258(0xe,DAT_2000033c);
    }
    else if (_DAT_200002dc == &LAB_00009038) {
      DAT_2000033c = DAT_2000033c | 0x80;
      FUN_0000d258(0xe,DAT_2000033c);
      FUN_0000c520(2);
    }
    local_9 = 1;
  }
  else {
    FUN_00018e44(s_audio_codec_i2c_read_error__0001c0f5);
    local_9 = 0;
  }
  return local_9;
}


