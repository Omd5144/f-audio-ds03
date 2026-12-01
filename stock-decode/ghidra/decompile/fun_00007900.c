/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007900  entry: 0x00007900
 * Size: 52 bytes   Signature: undefined FUN_00007900(void)
 */

void FUN_00007900(int param_1,uint *param_2,uint *param_3)

{
  if (param_3 != (uint *)0x0) {
    *param_3 = *(uint *)(param_1 + 0x5c) & 7;
  }
  if (param_2 != (uint *)0x0) {
    *param_2 = (*(uint *)(param_1 + 0x5c) & 0x7ffff) >> 0x10;
  }
  return;
}


