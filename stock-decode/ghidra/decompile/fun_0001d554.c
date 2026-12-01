/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d554  entry: 0x0001d554
 * Size: 40 bytes   Signature: undefined FUN_0001d554(void)
 */

/* WARNING: Removing unreachable block (ram,0x00008d92) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0001d554(uint param_1,uint param_2)

{
  FUN_00008d70(param_1 | 0xb0,0);
  FUN_00008d70(param_2 & 0xf,0);
  if (_DAT_200002d0 == 0) {
    _DAT_200002d0 = FUN_0000e8c8(1,0x78,0,(char)(param_2 >> 4) + '\x10');
  }
  return;
}


