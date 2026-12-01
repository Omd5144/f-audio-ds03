/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00005970  entry: 0x00005970
 * Size: 46 bytes   Signature: undefined FUN_00005970(void)
 */

uint FUN_00005970(int param_1)

{
  uint local_8;
  
  local_8 = 0;
  if (*(int *)(param_1 + 0xe0) * 0x40000000 < 0) {
    local_8 = *(uint *)(param_1 + 0xe0) & 1;
  }
  return local_8;
}


