/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004ec8  entry: 0x00004ec8
 * Size: 76 bytes   Signature: undefined FUN_00004ec8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00004ec8(byte param_1,byte param_2)

{
  _DAT_400d80f0 =
       _DAT_400d80f0 & ~(0xbf << ((param_1 & 0x1f) << 3)) |
       (param_2 & 0x3f) << ((param_1 & 0x1f) << 3);
  return;
}


