/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00003f60  entry: 0x00003f60
 * Size: 102 bytes   Signature: undefined FUN_00003f60(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00003f60(void)

{
  uint local_c;
  
  _DAT_400fc080 = _DAT_400fc080 | 3;
  _DAT_402e0140 = _DAT_402e0140 | 2;
  for (local_c = 0; local_c < 400000; local_c = local_c + 1) {
  }
  _DAT_400d8120 = _DAT_400d8120 & 0xfffff7ff | 0x1701;
  return 1;
}


