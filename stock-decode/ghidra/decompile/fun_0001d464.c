/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d464  entry: 0x0001d464
 * Size: 26 bytes   Signature: undefined FUN_0001d464(void)
 */

byte FUN_0001d464(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar2 = *DAT_0001d480 & 3;
  bVar1 = 0;
  if (bVar2 != 3) {
    bVar1 = bVar2;
  }
  if ((*DAT_0001d480 & 0xc0) != 0x80) {
    bVar1 = 0;
  }
  return bVar1;
}


