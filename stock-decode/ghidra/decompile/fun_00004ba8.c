/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004ba8  entry: 0x00004ba8
 * Size: 98 bytes   Signature: undefined FUN_00004ba8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00004ba8(uint *param_1)

{
  uint uVar1;
  
  uVar1 = ((_DAT_400d8000 & 0xfffe3fff) + (uint)(ushort)((ushort)(byte)param_1[1] << 0xe) + 0x10000
          & 0xffffcf80) + (*param_1 & 0x7f) + 0x2000;
  do {
  } while (-1 < (int)uVar1);
  _DAT_400d8000 = uVar1 & 0xfffeffff;
  return;
}


