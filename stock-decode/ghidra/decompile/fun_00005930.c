/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00005930  entry: 0x00005930
 * Size: 20 bytes   Signature: undefined FUN_00005930(void)
 */

void FUN_00005930(int param_1,uint param_2)

{
  *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | param_2;
  return;
}


