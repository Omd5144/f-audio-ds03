/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000a1e8  entry: 0x0000a1e8
 * Size: 48 bytes   Signature: undefined FUN_0000a1e8(void)
 */

void FUN_0000a1e8(short param_1)

{
  if (-1 < param_1) {
    *(int *)(((uint)(int)param_1 >> 5) * 4 + -0x1fff1f00) = 1 << ((int)param_1 & 0x1fU);
  }
  return;
}


