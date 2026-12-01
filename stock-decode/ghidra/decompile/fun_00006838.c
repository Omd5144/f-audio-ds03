/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00006838  entry: 0x00006838
 * Size: 58 bytes   Signature: undefined FUN_00006838(void)
 */

void FUN_00006838(int param_1,byte param_2,byte param_3)

{
  *(uint *)(param_1 + 8) =
       *(uint *)(param_1 + 8) & 0xfb00ffff | (param_2 & 1) << 0x1a | (uint)param_3 << 0x10;
  return;
}


