/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004e20  entry: 0x00004e20
 * Size: 166 bytes   Signature: undefined FUN_00004e20(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00004e20(byte *param_1)

{
  uint uVar1;
  
  uVar1 = ((_DAT_400d8030 & 0xfffe3fff) + (uint)(ushort)((ushort)param_1[0xc] << 0xe) + 0x10000 &
          0xffffcffe) + (*param_1 & 1) + 0x2000;
  _DAT_400d8050 = *(uint *)(param_1 + 4) & 0x3fffffff;
  _DAT_400d8060 = *(uint *)(param_1 + 8) & 0x3fffffff;
  _DAT_400d8040 =
       (*(ushort *)(param_1 + 0x12) & 0x7fff) + (uint)(ushort)((ushort)param_1[0x10] << 0xf) |
       (uint)*(ushort *)(param_1 + 0xe) << 0x10;
  do {
  } while (-1 < (int)uVar1);
  _DAT_400d8030 = uVar1 & 0xfffeffff;
  return;
}


