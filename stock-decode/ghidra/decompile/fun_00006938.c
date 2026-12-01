/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00006938  entry: 0x00006938
 * Size: 106 bytes   Signature: undefined FUN_00006938(void)
 */

void FUN_00006938(int param_1,byte param_2,byte param_3)

{
  if (param_2 < 4) {
    *(uint *)(param_1 + 4) = (param_3 & 7) << param_2 | *(uint *)(param_1 + 4) & ~(7 << param_2);
  }
  else {
    *(uint *)(param_1 + 4) = (param_3 & 3) << param_2 | *(uint *)(param_1 + 4) & ~(3 << param_2);
  }
  return;
}


