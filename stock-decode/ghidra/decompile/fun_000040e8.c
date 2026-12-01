/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000040e8  entry: 0x000040e8
 * Size: 32 bytes   Signature: undefined FUN_000040e8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_000040e8(void)

{
  uint uVar1;
  
  uVar1 = FUN_00004420();
  return uVar1 / (((_DAT_400fc014 & 0x1c00) >> 10) + 1);
}


