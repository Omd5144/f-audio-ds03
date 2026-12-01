/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004380  entry: 0x00004380
 * Size: 32 bytes   Signature: undefined FUN_00004380(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_00004380(void)

{
  uint uVar1;
  
  uVar1 = FUN_000040e8();
  return uVar1 / (((_DAT_400fc014 & 0x300) >> 8) + 1);
}


