/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00001230  entry: 0x00001230
 * Size: 54 bytes   Signature: undefined FUN_00001230(void)
 */

void FUN_00001230(int param_1,uint param_2)

{
  byte *pbVar1;
  
  pbVar1 = DAT_00001268;
  *DAT_00001268 = *DAT_00001268 & 7 | (byte)(param_2 << 3) | 0x80;
  pbVar1[0x3c] = ((byte)(param_2 >> 1) & 0x78) + (pbVar1[0x3c] & 7) + 0x80;
  *(undefined1 *)(param_1 + 0x16) = 0x19;
  *(byte *)(param_1 + 0x15) = *(byte *)(param_1 + 0x15) | 8;
  return;
}


