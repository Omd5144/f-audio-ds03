/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00003fc8  entry: 0x00003fc8
 * Size: 110 bytes   Signature: undefined FUN_00003fc8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00003fc8(void)

{
  if ((int)(_DAT_400d8010 * 0x40000) < 0) {
    _DAT_400d8010 = _DAT_400d8010 | 0x40;
  }
  else {
    FUN_00004f18(&DAT_000027fe);
  }
  _DAT_400d9000 = 0;
  _DAT_400d9030 = _DAT_400d9030 & 0x3fffffff | 0x18c000;
  return 1;
}


