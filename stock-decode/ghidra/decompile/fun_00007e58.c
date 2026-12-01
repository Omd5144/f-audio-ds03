/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007e58  entry: 0x00007e58
 * Size: 32 bytes   Signature: undefined FUN_00007e58(void)
 */

void FUN_00007e58(int param_1,uint param_2,uint param_3)

{
  *(uint *)(param_1 + 0x58) = param_2 & 3 | (param_3 & 3) << 0x10;
  return;
}


