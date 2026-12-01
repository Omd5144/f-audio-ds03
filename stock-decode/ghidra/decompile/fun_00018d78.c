/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00018d78  entry: 0x00018d78
 * Size: 36 bytes   Signature: undefined FUN_00018d78(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00018d78(void)

{
  if ((_DAT_e000ed04 & 0x1ff) == 0) {
    *(undefined4 *)(_DAT_2000006c + 0x1c) = 0;
    return _DAT_2000006c;
  }
  return _DAT_2000006c;
}


