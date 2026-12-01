/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007310  entry: 0x00007310
 * Size: 176 bytes   Signature: undefined FUN_00007310(void)
 */

uint FUN_00007310(uint param_1,int param_2,uint param_3,uint param_4,int param_5)

{
  uint local_1c;
  uint local_14;
  
  if (param_1 == 0) {
    FUN_0000a408(s_sourceClock_Hz_>_0U_0001be47,s_______Device_MIMXRT1052_drivers__0001be5b,0xdf);
  }
  local_14 = 1;
  for (; param_5 != 0; param_5 = param_5 + -1) {
    local_14 = local_14 << 1;
  }
  local_1c = ((uint)(param_2 * 10) /
              (uint)(1000000 / (((ulonglong)param_1 / (ulonglong)local_14) / 1000)) + 5) / 10;
  if (local_1c < param_3) {
    local_1c = param_3;
  }
  if (param_4 < local_1c) {
    local_1c = param_4;
  }
  return local_1c;
}


