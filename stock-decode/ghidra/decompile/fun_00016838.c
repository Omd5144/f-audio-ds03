/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00016838  entry: 0x00016838
 * Size: 114 bytes   Signature: undefined FUN_00016838(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00016838(undefined4 *param_1,undefined4 param_2,byte param_3,byte param_4,byte param_5)

{
  _DAT_400d81b4 = 0x180000;
  param_1[0xd] = 0x4000;
  param_1[0xd] = 0x8000;
  *param_1 = 0;
  param_1[4] = (param_1[4] & 0xfff0f0f0) +
               (((uint)param_3 | (uint)param_4 << 0x10) & 0xf000f | (param_5 & 0xf) << 8);
  return;
}


