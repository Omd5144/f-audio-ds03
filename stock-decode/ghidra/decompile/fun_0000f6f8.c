/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000f6f8  entry: 0x0000f6f8
 * Size: 74 bytes   Signature: undefined FUN_0000f6f8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

byte FUN_0000f6f8(char param_1)

{
  byte bVar1;
  byte local_1;
  
  bVar1 = (byte)((uint)_DAT_401b8000 >> 0x18);
  if (param_1 == '\0') {
    local_1 = (bVar1 & 8) >> 3;
  }
  else {
    local_1 = (bVar1 & 0x10) >> 4;
  }
  local_1 = local_1 ^ 1;
  return local_1;
}


