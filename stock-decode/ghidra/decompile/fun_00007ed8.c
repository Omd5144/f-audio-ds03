/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007ed8  entry: 0x00007ed8
 * Size: 98 bytes   Signature: undefined FUN_00007ed8(void)
 */

int FUN_00007ed8(int param_1)

{
  uint uVar1;
  int local_10;
  
  local_10 = FUN_00007f40(param_1);
  if (local_10 == 0) {
    *(undefined4 *)(param_1 + 0x60) = 0x200;
    local_10 = 0;
    do {
      if (local_10 != 0) {
        return local_10;
      }
      uVar1 = FUN_00007938(param_1);
      local_10 = FUN_000077a8(param_1,uVar1);
    } while ((-1 < (int)((uVar1 >> 8) * 0x40000000)) || ((uVar1 & 1) == 0));
    FUN_00007838(param_1,0x200);
  }
  return local_10;
}


