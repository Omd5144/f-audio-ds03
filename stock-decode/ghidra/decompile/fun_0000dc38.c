/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000dc38  entry: 0x0000dc38
 * Size: 76 bytes   Signature: undefined FUN_0000dc38(void)
 */

int FUN_0000dc38(uint param_1,undefined4 param_2)

{
  int local_c;
  
  param_1 = param_1 & 3;
  local_c = FUN_0000dbc0(param_1);
  if ((local_c == 0) && (local_c = FUN_0000dbd8(param_1,0xd8,param_2), local_c == 0)) {
    local_c = FUN_0000de98(param_1);
  }
  return local_c;
}


