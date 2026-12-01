/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00005d80  entry: 0x00005d80
 * Size: 88 bytes   Signature: undefined FUN_00005d80(void)
 */

void FUN_00005d80(undefined1 *param_1,undefined1 param_2,uint param_3)

{
  uint local_14;
  undefined1 *local_10;
  
  if (param_1 == (undefined1 *)0x0) {
    FUN_0000a408(s_src____NULL_0001bdde,s_______Device_MIMXRT1052_drivers__0001bdf6,0x78);
  }
  local_10 = param_1;
  for (local_14 = 0; local_14 < param_3; local_14 = local_14 + 1) {
    *local_10 = param_2;
    local_10 = local_10 + 1;
  }
  return;
}


