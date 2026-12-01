/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004dd0  entry: 0x00004dd0
 * Size: 76 bytes   Signature: undefined FUN_00004dd0(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00004dd0(byte param_1,byte param_2)

{
  _DAT_400d8100 =
       _DAT_400d8100 & ~(0xbf << ((param_1 & 0x1f) << 3)) |
       (param_2 & 0x3f) << ((param_1 & 0x1f) << 3);
  return;
}


