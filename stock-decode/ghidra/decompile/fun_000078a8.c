/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000078a8  entry: 0x000078a8
 * Size: 86 bytes   Signature: undefined FUN_000078a8(void)
 */

void FUN_000078a8(undefined1 *param_1)

{
  FUN_0000267c(param_1,0,0x1c);
  *param_1 = 1;
  param_1[2] = 0;
  param_1[1] = 1;
  param_1[3] = 0;
  param_1[4] = 0;
  *(undefined1 **)(param_1 + 8) = &LAB_000186a0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  param_1[0x14] = 0;
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  param_1[0x17] = 0;
  param_1[0x18] = 1;
  return;
}


