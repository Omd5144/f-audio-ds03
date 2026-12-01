/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000049a0  entry: 0x000049a0
 * Size: 104 bytes   Signature: undefined FUN_000049a0(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_000049a0(void)

{
  uint local_c;
  
  if ((int)(_DAT_400fc014 * 0x2000000) < 0) {
    if ((int)(_DAT_400fc014 * 0x1000000) < 0) {
      local_c = FUN_00004ad8(1);
    }
    else {
      local_c = FUN_00004a08(2);
    }
  }
  else {
    local_c = FUN_00004420();
  }
  return local_c / (((_DAT_400fc014 & 0x70000) >> 0x10) + 1);
}


