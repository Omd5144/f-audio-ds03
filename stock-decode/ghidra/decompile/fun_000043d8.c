/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000043d8  entry: 0x000043d8
 * Size: 68 bytes   Signature: undefined FUN_000043d8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_000043d8(void)

{
  uint local_c;
  
  if ((int)(_DAT_400fc01c * 0x2000000) < 0) {
    local_c = FUN_000043a0();
  }
  else {
    local_c = FUN_00004380();
  }
  return local_c / ((_DAT_400fc01c & 0x3f) + 1);
}


