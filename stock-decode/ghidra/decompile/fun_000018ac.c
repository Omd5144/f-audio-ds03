/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000018ac  entry: 0x000018ac
 * Size: 30 bytes   Signature: undefined FUN_000018ac(void)
 */

/* WARNING: Removing unreachable block (ram,0x00008d92) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000018ac(char param_1)

{
  FUN_00008d70(0x81,0);
  if (_DAT_200002d0 == 0) {
    _DAT_200002d0 = FUN_0000e8c8(1,0x78,0,param_1 << 5);
  }
  return;
}


