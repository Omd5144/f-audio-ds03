/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004f18  entry: 0x00004f18
 * Size: 94 bytes   Signature: undefined FUN_00004f18(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00004f18(byte *param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = (_DAT_400d8010 & 0xfffe3fff) + (uint)(ushort)((ushort)param_1[1] << 0xe) + 0x10000;
  uVar1 = (*param_1 & 1) << 1;
  do {
  } while (-1 < (int)(uVar2 & 0xfffffffd | uVar1 | 0x3040));
  _DAT_400d8010 = uVar2 & 0xfffefffd | uVar1 | 0x3040;
  return;
}


