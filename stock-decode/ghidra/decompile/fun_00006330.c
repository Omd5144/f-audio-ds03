/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00006330  entry: 0x00006330
 * Size: 160 bytes   Signature: undefined FUN_00006330(void)
 */

void FUN_00006330(int param_1,uint param_2,undefined4 *param_3,uint param_4)

{
  int iVar1;
  undefined4 *local_20;
  uint local_1c;
  undefined4 *local_14;
  
  if (0x3f < param_2) {
    FUN_0000a408(s_index_<_64U_0001bdea,s_______Device_MIMXRT1052_drivers__0001bdf6,0x24e);
  }
  do {
    iVar1 = FUN_00005970(param_1);
  } while (iVar1 == 0);
  *(undefined4 *)(param_1 + 0x18) = 0x5af05af0;
  *(undefined4 *)(param_1 + 0x1c) = 2;
  local_20 = (undefined4 *)(param_1 + param_2 * 4 + 0x200);
  local_14 = param_3;
  for (local_1c = 0; local_1c < param_4; local_1c = local_1c + 1) {
    *local_20 = *local_14;
    local_20 = local_20 + 1;
    local_14 = local_14 + 1;
  }
  *(undefined4 *)(param_1 + 0x18) = 0x5af05af0;
  *(undefined4 *)(param_1 + 0x1c) = 1;
  return;
}


