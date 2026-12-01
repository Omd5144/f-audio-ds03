/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004958  entry: 0x00004958
 * Size: 72 bytes   Signature: undefined FUN_00004958(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00004958(void)

{
  undefined4 local_c;
  
  if ((_DAT_400fc00c & 1) == 0) {
    local_c = FUN_00004570(0x10000d);
  }
  else if ((_DAT_400fc00c & 1) == 1) {
    local_c = 24000000;
  }
  else {
    local_c = 0;
  }
  return local_c;
}


