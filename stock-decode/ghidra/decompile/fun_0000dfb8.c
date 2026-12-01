/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000dfb8  entry: 0x0000dfb8
 * Size: 72 bytes   Signature: undefined FUN_0000dfb8(void)
 */

int FUN_0000dfb8(uint param_1)

{
  int local_c;
  
  param_1 = param_1 & 3;
  local_c = FUN_0000dbc0(param_1);
  if ((local_c == 0) && (local_c = FUN_0000dab0(param_1,0x60), local_c == 0)) {
    local_c = FUN_0000e258(param_1);
  }
  return local_c;
}


