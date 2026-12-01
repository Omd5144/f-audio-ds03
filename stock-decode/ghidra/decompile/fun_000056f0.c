/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000056f0  entry: 0x000056f0
 * Size: 196 bytes   Signature: undefined FUN_000056f0(void)
 */

void FUN_000056f0(int param_1,byte param_2,uint *param_3)

{
  *(uint *)(param_1 + (uint)param_2 * 4 + 0x480) =
       (*(byte *)((int)param_3 + 0xf) & 3) << 0x14 | (*(byte *)((int)param_3 + 0xe) & 3) << 0x18 |
       ((byte)param_3[4] & 7) << 0x10 | (*(byte *)((int)param_3 + 0x11) & 7) << 0xc |
       (*(byte *)((int)param_3 + 0x12) & 7) << 8 | (*(byte *)((int)param_3 + 0x13) & 3) << 4 |
       ((byte)param_3[5] & 1) << 1;
  *(uint *)(param_1 + (uint)param_2 * 4 + 0x500) = (uint)(ushort)param_3[6];
  *(uint *)(param_1 + (uint)param_2 * 4 + 0x400) =
       (((byte)param_3[1] & 1) << 0x17 | (*param_3 & 0x3f) << 0x18 |
        (*(byte *)((int)param_3 + 5) & 1) << 0x16 | (*(byte *)((int)param_3 + 6) & 3) << 0x10 |
       (param_3[2] & 0x1f) << 8) + (uint)(byte)((char)param_3[3] << 7) +
       (*(byte *)((int)param_3 + 0xd) & 3);
  return;
}


