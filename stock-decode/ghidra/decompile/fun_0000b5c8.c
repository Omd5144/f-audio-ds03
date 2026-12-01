/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000b5c8  entry: 0x0000b5c8
 * Size: 690 bytes   Signature: undefined FUN_0000b5c8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000b5c8(int param_1,char param_2)

{
  int iVar1;
  byte local_20;
  byte local_1c;
  byte local_16;
  byte local_13;
  byte local_11;
  byte local_f;
  
  if ((_DAT_200002dc == &DAT_00009028) || (_DAT_200002dc == &DAT_00009018)) {
    if (param_2 == '\0') {
      if ((param_1 < 1) || (2 < param_1)) {
        local_f = DAT_20000335 & 0xfc;
      }
      else {
        local_f = DAT_20000335 & ~(byte)param_1;
      }
    }
    else if ((param_1 < 1) || (2 < param_1)) {
      local_f = DAT_20000335 | 3;
    }
    else {
      local_f = DAT_20000335 | (byte)param_1;
    }
    if ((local_f != DAT_20000335) && (iVar1 = FUN_0000d258(7,local_f), iVar1 == 0)) {
      DAT_20000335 = local_f;
    }
  }
  else if (((_DAT_200002dc == &LAB_00009038) || (_DAT_200002dc == &LAB_00009118)) ||
          (_DAT_200002dc == &LAB_00009218)) {
    if (param_2 == '\0') {
      local_11 = DAT_20000335 & 0xfe;
    }
    else {
      local_11 = DAT_20000335 | 1;
    }
    if ((local_11 != DAT_20000335) && (iVar1 = FUN_0000d258(7,local_11), iVar1 == 0)) {
      DAT_20000335 = local_11;
    }
  }
  else if (_DAT_200002dc == &LAB_00009038_1) {
    if (param_1 == 0) {
      local_1c = 0xff;
    }
    else {
      local_1c = 0xf0;
      if (param_1 == 1) {
        local_1c = 0xf;
      }
    }
    if (param_2 == '\0') {
      local_13 = DAT_20000384 & ~local_1c;
    }
    else {
      local_13 = DAT_20000384 | local_1c;
    }
    if ((local_13 != DAT_20000384) && (iVar1 = FUN_0000d258(0x56,local_13), iVar1 == 0)) {
      DAT_20000384 = local_13;
    }
  }
  else if (_DAT_200002dc == (undefined *)0x90391) {
    if (param_1 == 0) {
      local_20 = 3;
    }
    else {
      local_20 = 1;
      if (param_1 != 1) {
        local_20 = 2;
      }
    }
    if (param_2 == '\0') {
      local_16 = DAT_20000384 & ~local_20;
    }
    else {
      local_16 = DAT_20000384 | local_20;
    }
    if ((local_16 != DAT_20000384) && (iVar1 = FUN_0000d258(0x56,local_16), iVar1 == 0)) {
      DAT_20000384 = local_16;
    }
  }
  return;
}


