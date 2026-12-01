/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00002d48  entry: 0x00002d48
 * Size: 88 bytes   Signature: undefined FUN_00002d48(void)
 */

uint FUN_00002d48(uint param_1)

{
  uint uVar1;
  uint local_10;
  
  local_10 = FUN_000025e0(param_1 << 0xe,param_1 >> 0x12,1000,0);
  while (uVar1 = (uint)((ulonglong)local_10 * 1000) >> 0xe |
                 (int)((ulonglong)local_10 * 1000 >> 0x20) << 0x12, uVar1 != param_1) {
    if (uVar1 < param_1) {
      local_10 = local_10 + 1;
    }
    else {
      local_10 = local_10 - 1;
    }
  }
  return local_10;
}


