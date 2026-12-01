/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004ff8  entry: 0x00004ff8
 * Size: 34 bytes   Signature: undefined FUN_00004ff8(void)
 */

uint FUN_00004ff8(int param_1,uint param_2)

{
  return *(uint *)(param_1 + (param_2 >> 0x10 & 0xfff)) >> (param_2 & 0x1f) & 1;
}


