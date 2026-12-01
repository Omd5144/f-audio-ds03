/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00005b30  entry: 0x00005b30
 * Size: 586 bytes   Signature: undefined FUN_00005b30(void)
 */

void FUN_00005b30(uint *param_1,byte *param_2)

{
  int iVar1;
  byte local_15;
  
  iVar1 = FUN_00005ad8(param_1);
  FUN_00002fd0((int)*(short *)(&LAB_00002e4e + iVar1 * 2));
  *param_1 = *param_1 & 0xfffffffd;
  FUN_00006130(param_1);
  *param_1 = (param_2[3] & 1) << 0xc | (*param_2 & 3) << 4 | (uint)param_2[10] << 0x10 |
             (uint)param_2[0x10] << 0x18 | (param_2[1] & 1) << 0xe | (param_2[4] & 1) << 0xb |
             (param_2[2] & 1) << 0xd | (param_2[0xe] & 1) << 7 | (param_2[0xf] & 1) << 6 | 2;
  param_1[1] = CONCAT22(*(undefined2 *)(param_2 + 8),*(undefined2 *)(param_2 + 0x12));
  param_1[2] = param_1[2] & 0xf777ff |
               (uint)param_2[0x14] << 0x18 | (param_2[5] & 1) << 0x13 | (param_2[6] & 1) << 0xf |
               (param_2[0x2e] & 1) << 0xb;
  param_1[3] = param_1[3] & 0xffffff87 |
               (param_2[0x2f] & 1) << 6 | (param_2[0x30] & 1) << 5 | (param_2[0x31] & 1) << 4 |
               (param_2[0x32] & 1) << 3;
  for (local_15 = 0; local_15 < 4; local_15 = local_15 + 1) {
    param_1[local_15 + 8] =
         param_1[local_15 + 8] & 0x7cf0ff00 |
         ((*(ushort *)(param_2 + (uint)local_15 * 6 + 0x18) & 0x7ff) >> 3) +
         ((param_2[(uint)local_15 * 6 + 0x16] & 3) << 0x18 |
          (uint)param_2[(uint)local_15 * 6 + 0x1a] << 0x1f |
         (param_2[(uint)local_15 * 6 + 0x17] & 0xf) << 0x10);
  }
  param_1[0x2e] = param_1[0x2e] & 0xffffffc3;
  param_1[0x2e] = param_1[0x2e] | (param_2[0xc] >> 1 & 0x3c) - 4 & 0x3c;
  param_1[0x2f] = param_1[0x2f] & 0xffffffc3;
  param_1[0x2f] = param_1[0x2f] | (param_2[0xb] >> 1 & 0x3c) - 4 & 0x3c;
  for (local_15 = 0; local_15 < 4; local_15 = local_15 + 1) {
    param_1[local_15 + 0x18] = 0;
  }
  return;
}


