/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000043a0  entry: 0x000043a0
 * Size: 52 bytes   Signature: undefined FUN_000043a0(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_000043a0(void)

{
  undefined4 local_4;
  
  if (_DAT_400d8270 * 0x8000000 < 0) {
    local_4 = 24000000;
  }
  else {
    local_4 = _DAT_20001f1c;
  }
  return local_4;
}


