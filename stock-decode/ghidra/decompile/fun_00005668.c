/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00005668  entry: 0x00005668
 * Size: 130 bytes   Signature: undefined FUN_00005668(void)
 */

void FUN_00005668(int param_1,byte param_2,uint *param_3)

{
  *(uint *)(param_1 + (uint)param_2 * 4 + 0x100) =
       ((param_3[4] & 0x1f) << 0x10 | ((byte)param_3[5] & 1) << 8 |
       (*(byte *)((int)param_3 + 0x15) & 3) << 4) + (*(byte *)((int)param_3 + 0x16) & 3);
  *(uint *)(param_1 + (uint)param_2 * 4 + 0x80) =
       (((byte)param_3[1] & 1) << 0x17 | (*param_3 & 3) << 0x18 |
        (*(byte *)((int)param_3 + 5) & 3) << 0x10 | (param_3[2] & 0x1f) << 8) +
       (uint)(byte)((char)param_3[3] << 7) + (*(byte *)((int)param_3 + 0xd) & 7);
  return;
}


