/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d438  entry: 0x0001d438
 * Size: 36 bytes   Signature: undefined FUN_0001d438(void)
 */

bool FUN_0001d438(void)

{
  int iVar1;
  
  iVar1 = FUN_00000720();
  if ((iVar1 == 0) || ((*DAT_0001d45c & 3) != 0)) {
    return false;
  }
  return (*DAT_0001d460 & 3) == 0;
}


