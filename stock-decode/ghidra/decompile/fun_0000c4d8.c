/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000c4d8  entry: 0x0000c4d8
 * Size: 68 bytes   Signature: undefined FUN_0000c4d8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000c4d8(byte param_1)

{
  if ((param_1 & 1) == 0) {
    _DAT_401b8084 = 0x40000000;
  }
  else {
    _DAT_401b8088 = 0x40000000;
  }
  _DAT_401b8004 = _DAT_401b8004 | 0x40000000;
  return;
}


