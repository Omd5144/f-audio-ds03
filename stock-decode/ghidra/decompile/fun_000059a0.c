/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000059a0  entry: 0x000059a0
 * Size: 306 bytes   Signature: undefined FUN_000059a0(void)
 */

void FUN_000059a0(undefined1 *param_1)

{
  byte local_e;
  byte local_d;
  
  FUN_00005d80(param_1,0,0x34);
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 1;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  *(undefined2 *)(param_1 + 8) = 0xffff;
  param_1[10] = 0xff;
  param_1[0xb] = 8;
  param_1[0xc] = 8;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  param_1[0x10] = 0xff;
  *(undefined2 *)(param_1 + 0x12) = 0xffff;
  param_1[0x14] = 0x20;
  FUN_00005d80(param_1 + 0x16,0,0x18);
  for (local_d = 0; local_d < 2; local_d = local_d + 1) {
    param_1[(uint)local_d * 6 + 0x1a] = 1;
    param_1[(uint)local_d * 6 + 0x17] = 0xf;
    *(undefined2 *)(param_1 + (uint)local_d * 6 + 0x18) = 0;
  }
  for (local_e = 2; local_e < 4; local_e = local_e + 1) {
    param_1[(uint)local_e * 6 + 0x1a] = 1;
    *(undefined2 *)(param_1 + (uint)local_e * 6 + 0x18) = 0x100;
  }
  param_1[0x2e] = 0;
  param_1[0x2f] = 0;
  param_1[0x30] = 0;
  param_1[0x31] = 0;
  param_1[0x32] = 0;
  return;
}


