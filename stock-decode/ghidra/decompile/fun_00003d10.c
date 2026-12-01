/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00003d10  entry: 0x00003d10
 * Size: 102 bytes   Signature: undefined FUN_00003d10(void)
 */

void FUN_00003d10(ushort param_1,byte param_2)

{
  if (6 < (uint)(int)(short)param_1 >> 8) {
    FUN_0000a408(s_index_<__6UL_0001bc9b,s_______Device_MIMXRT1052_drivers__0001bce4,0x5bf);
  }
  FUN_00009f08(((uint)(int)(short)param_1 >> 8) * 4 + 0x400fc068,3 << (param_1 & 0x1f),
               (uint)param_2 << (param_1 & 0x1f));
  return;
}


