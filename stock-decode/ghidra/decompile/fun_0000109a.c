/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000109a  entry: 0x0000109a
 * Size: 32 bytes   Signature: undefined FUN_0000109a(void)
 */

void FUN_0000109a(byte *param_1)

{
  uint uVar1;
  
  param_1[0x18] = 0;
  param_1[0x19] = 0;
  param_1[0x1a] = 0;
  param_1[0x1b] = 0;
  param_1[0xf] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  uVar1 = (uint)*param_1;
  param_1[0xc] = (byte)((uVar1 & 3) >> 1);
  param_1[0xb] = (byte)((uVar1 & 7) >> 2);
  param_1[10] = (byte)((uVar1 & 0xf) >> 3);
  return;
}


