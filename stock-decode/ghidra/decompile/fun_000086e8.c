/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000086e8  entry: 0x000086e8
 * Size: 28 bytes   Signature: undefined FUN_000086e8(void)
 */

void FUN_000086e8(int param_1)

{
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 2;
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & 0xfffffffd;
  return;
}


