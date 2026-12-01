/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00012f60  entry: 0x00012f60
 * Size: 58 bytes   Signature: undefined FUN_00012f60(void)
 */

void FUN_00012f60(int param_1,uint param_2,byte param_3,byte param_4)

{
  param_2 = param_2 | (uint)param_3 << 0x18;
  if ((param_4 & 1) != 0) {
    param_2 = param_2 | 0x80000000;
  }
  FUN_000179b8(*(undefined4 *)(param_1 + 4),6,param_2,0);
  return;
}


