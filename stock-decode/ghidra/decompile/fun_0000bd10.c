/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000bd10  entry: 0x0000bd10
 * Size: 156 bytes   Signature: undefined FUN_0000bd10(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000bd10(void)

{
  if (_DAT_200002dc == &LAB_00009038) {
    DAT_20000335 = DAT_20000335 & 0x1f | DAT_200002e0 << 5;
    FUN_0000d258(7,DAT_20000335);
  }
  else if ((_DAT_200002dc == &LAB_00009038_1) || (_DAT_200002dc == (undefined1 *)0x90391)) {
    DAT_20000386 = (DAT_20000336 & 0xf8) + (DAT_200002e0 & 7);
    FUN_0000d258(0x58,DAT_20000386);
  }
  return;
}


