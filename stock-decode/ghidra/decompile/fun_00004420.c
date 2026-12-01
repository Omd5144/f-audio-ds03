/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004420  entry: 0x00004420
 * Size: 278 bytes   Signature: undefined FUN_00004420(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00004420(void)

{
  uint uVar1;
  uint local_c;
  
  if ((int)(_DAT_400fc014 * 0x40) < 0) {
    uVar1 = _DAT_400fc018 & 0x3000;
    if (uVar1 == 0) {
      local_c = FUN_00004570(0x10000d);
    }
    else if (uVar1 == 0x1000) {
      local_c = FUN_000043a0();
    }
    else if (uVar1 == 0x2000) {
      local_c = FUN_00004570(0x30000d);
    }
    else {
      local_c = 0;
    }
    local_c = local_c / (((_DAT_400fc014 & 0x38000000) >> 0x1b) + 1);
  }
  else {
    uVar1 = _DAT_400fc018 & 0xc0000;
    if (uVar1 == 0) {
      local_c = FUN_00004570(0x30000d);
    }
    else if (uVar1 == 0x40000) {
      local_c = FUN_00004a08(2);
    }
    else if (uVar1 == 0x80000) {
      local_c = FUN_00004a08(0);
    }
    else if (uVar1 == 0xc0000) {
      local_c = FUN_00004570(0xd);
      local_c = local_c / ((_DAT_400fc010 & 7) + 1);
    }
    else {
      local_c = 0;
    }
  }
  return local_c;
}


