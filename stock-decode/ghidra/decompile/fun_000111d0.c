/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000111d0  entry: 0x000111d0
 * Size: 144 bytes   Signature: undefined FUN_000111d0(void)
 */

int FUN_000111d0(byte *param_1,byte *param_2)

{
  byte local_e;
  byte local_d;
  int local_c;
  byte *local_8;
  byte *local_4;
  
  local_c = 0;
  local_8 = param_2;
  local_4 = param_1;
  while( true ) {
    if (local_c != 0) {
      return local_c;
    }
    local_d = *local_4;
    local_e = *local_8;
    if ((local_d == 0) && (local_e == 0)) break;
    if ((0x60 < local_d) && (local_d < 0x7b)) {
      local_d = local_d - 0x20;
    }
    if ((0x60 < local_e) && (local_e < 0x7b)) {
      local_e = local_e - 0x20;
    }
    local_c = (uint)local_d - (uint)local_e;
    local_8 = local_8 + 1;
    local_4 = local_4 + 1;
  }
  return 0;
}


