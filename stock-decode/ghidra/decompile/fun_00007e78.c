/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007e78  entry: 0x00007e78
 * Size: 92 bytes   Signature: undefined FUN_00007e78(void)
 */

int FUN_00007e78(int param_1,byte param_2,byte param_3)

{
  int local_14;
  
  local_14 = FUN_00007258(param_1);
  if (local_14 == 0) {
    FUN_00007838(param_1,0x7f00);
    *(uint *)(param_1 + 0x24) = *(uint *)(param_1 + 0x24) & 0xfffffeff;
    local_14 = FUN_00007f40(param_1);
    if (local_14 == 0) {
      *(uint *)(param_1 + 0x60) = ((uint)param_3 | (uint)param_2 << 1) + 0x400;
    }
  }
  return local_14;
}


