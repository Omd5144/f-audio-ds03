/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000df58  entry: 0x0000df58
 * Size: 92 bytes   Signature: undefined FUN_0000df58(void)
 */

int FUN_0000df58(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5)

{
  int local_c;
  
  local_c = FUN_0000ded8(param_1,param_2,param_3,param_4,param_5);
  if ((local_c == 0) && (local_c = FUN_0000dbd8(param_1,0x10,param_2), local_c == 0)) {
    local_c = FUN_0000de98(param_1);
  }
  return local_c;
}


