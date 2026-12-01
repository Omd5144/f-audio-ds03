/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000ddc0  entry: 0x0000ddc0
 * Size: 92 bytes   Signature: undefined FUN_0000ddc0(void)
 */

int FUN_0000ddc0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                undefined4 param_5)

{
  int local_c;
  
  local_c = FUN_0000dbd8(param_1,0x13,param_2);
  if ((local_c == 0) && (local_c = FUN_0000de98(param_1), local_c == 0)) {
    local_c = FUN_0000dd60(param_1,param_2,param_3,param_4,param_5);
  }
  return local_c;
}


