/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00000f84  entry: 0x00000f84
 * Size: 20 bytes   Signature: undefined FUN_00000f84(void)
 */

byte FUN_00000f84(void)

{
  byte bVar1;
  
  bVar1 = *DAT_00000f98 + 1;
  if (9 < bVar1) {
    bVar1 = 0;
  }
  *DAT_00000f98 = bVar1;
  return bVar1;
}


