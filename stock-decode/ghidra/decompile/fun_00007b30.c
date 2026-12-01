/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007b30  entry: 0x00007b30
 * Size: 98 bytes   Signature: undefined FUN_00007b30(void)
 */

int FUN_00007b30(int param_1,byte *param_2,int param_3)

{
  byte *local_1c;
  int local_18;
  int local_14;
  
  local_18 = 0;
  local_1c = param_2;
  local_14 = param_3;
  if (param_2 == (byte *)0x0) {
    FUN_0000a408(s_NULL____txBuff_0001be87,s_______Device_MIMXRT1052_drivers__0001be5b,0x3a7);
  }
  while ((local_14 != 0 && (local_18 = FUN_00007f40(param_1), local_18 == 0))) {
    *(uint *)(param_1 + 0x60) = (uint)*local_1c;
    local_1c = local_1c + 1;
    local_14 = local_14 + -1;
  }
  return local_18;
}


