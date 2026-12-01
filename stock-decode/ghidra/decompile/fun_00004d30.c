/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004d30  entry: 0x00004d30
 * Size: 130 bytes   Signature: undefined FUN_00004d30(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00004d30(byte param_1)

{
  if ((param_1 & 1) != 0) {
    FUN_0000a408(s__bypassXtalOsc_0001bc3e,s_______Device_MIMXRT1052_drivers__0001bc12,0xc0);
  }
  do {
  } while (-1 < _DAT_400d8270 * 0x8000);
  _DAT_400d8154 = 0x10000;
  do {
  } while (-1 < _DAT_400d8150 * 0x10000);
  _DAT_400d8158 = 0x10000;
  return;
}


