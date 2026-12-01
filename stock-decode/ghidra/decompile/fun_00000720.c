/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00000720  entry: 0x00000720
 * Size: 28 bytes   Signature: undefined FUN_00000720(void)
 */

bool FUN_00000720(void)

{
  if (*DAT_0000073c == 0) {
    return false;
  }
  return (*DAT_00000740 & 3) == 3;
}


