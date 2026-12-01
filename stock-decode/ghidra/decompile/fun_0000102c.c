/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000102c  entry: 0x0000102c
 * Size: 70 bytes   Signature: undefined FUN_0000102c(void)
 */

void FUN_0000102c(byte *param_1)

{
  byte bVar1;
  undefined4 uVar2;
  
  *DAT_00001074 = *DAT_00001074 | 0x1000000;
  *DAT_00001078 = *DAT_00001078 | 1;
  param_1[0xe] = 0;
  param_1[0xf] = 0;
  param_1[0x10] = 0;
  param_1[0x11] = 0;
  param_1[10] = 0;
  param_1[0xb] = 0;
  param_1[0xc] = 0;
  param_1[0xd] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  uVar2 = *DAT_0000107c;
  param_1[0x14] = 0;
  param_1[0x15] = 0;
  param_1[0x16] = 0;
  param_1[0x17] = 0;
  param_1[0x18] = 0;
  param_1[0x19] = 0;
  param_1[0x1a] = 0;
  param_1[0x1b] = 0;
  param_1[0x1c] = 0;
  param_1[0x1d] = 0;
  param_1[0x1e] = 0;
  param_1[0x1f] = 0;
  param_1[0x20] = 0;
  param_1[0x21] = 0;
  param_1[0x22] = 0;
  param_1[0x23] = 0;
  param_1[0x24] = 0;
  param_1[0x25] = 0;
  param_1[0x26] = 0;
  param_1[0x27] = 0;
  param_1[0x28] = 0;
  param_1[0x29] = 0;
  param_1[0x2a] = 0;
  param_1[0x2b] = 0;
  param_1[0x2c] = 0;
  param_1[0x2d] = 0;
  param_1[0x2e] = 0;
  param_1[0x2f] = 0;
  bVar1 = ~(byte)uVar2 & 0xe;
  param_1[1] = bVar1;
  *param_1 = bVar1;
                    /* WARNING: Could not recover jumptable at 0x00001070. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_00001080)(0);
  return;
}


