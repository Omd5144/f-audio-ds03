/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000d1f0  entry: 0x0000d1f0
 * Size: 68 bytes   Signature: undefined FUN_0000d1f0(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000d1f0(void)

{
  int local_10;
  int local_c;
  
  local_c = 0x20000;
  _DAT_200002f4 = 0;
  for (local_10 = 0x4000; 0 < local_10; local_10 = local_10 + -0x1000) {
    FUN_0000e000(0,local_c);
    local_c = local_c + 0x1000;
  }
  return;
}


