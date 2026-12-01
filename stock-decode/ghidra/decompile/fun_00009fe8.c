/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00009fe8  entry: 0x00009fe8
 * Size: 48 bytes   Signature: undefined FUN_00009fe8(void)
 */

void FUN_00009fe8(short param_1)

{
  if (-1 < param_1) {
    *(int *)(((uint)(int)param_1 >> 5) * 4 + -0x1fff1d80) = 1 << ((int)param_1 & 0x1fU);
  }
  return;
}


