/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00008c88  entry: 0x00008c88
 * Size: 228 bytes   Signature: undefined FUN_00008c88(void)
 */

void FUN_00008c88(int param_1)

{
  byte local_10;
  byte local_f;
  byte local_e;
  byte local_d;
  
  if (param_1 == 0) {
    for (local_f = 1; local_f < 3; local_f = local_f + 1) {
      FUN_00008d70(local_f + 0xb0);
      FUN_00008d70(0);
      FUN_00008d70(0x10,0);
      for (local_10 = 0; local_10 < 0x80; local_10 = local_10 + 1) {
        FUN_00008d70(0,1);
      }
    }
  }
  else {
    for (local_d = 0; local_d < 4; local_d = local_d + 1) {
      FUN_00008d70(local_d + 0xb0);
      FUN_00008d70(0);
      FUN_00008d70(0x10,0);
      for (local_e = 0; local_e < 0x80; local_e = local_e + 1) {
        FUN_00008d70(0,1);
      }
    }
  }
  return;
}


