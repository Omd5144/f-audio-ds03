/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00010e70  entry: 0x00010e70
 * Size: 52 bytes   Signature: undefined FUN_00010e70(void)
 */

void FUN_00010e70(undefined1 *param_1,undefined1 *param_2,int param_3)

{
  undefined1 *local_14;
  undefined1 *local_10;
  int local_c;
  
  local_14 = param_2;
  local_10 = param_1;
  local_c = param_3;
  while (0 < local_c) {
    *local_10 = *local_14;
    local_14 = local_14 + 1;
    local_10 = local_10 + 1;
    local_c = local_c + -1;
  }
  return;
}


