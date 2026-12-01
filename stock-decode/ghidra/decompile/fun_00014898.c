/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00014898  entry: 0x00014898
 * Size: 78 bytes   Signature: undefined FUN_00014898(void)
 */

void FUN_00014898(undefined4 param_1)

{
  byte local_d;
  
  for (local_d = 0; local_d < 8; local_d = local_d + 1) {
    FUN_00015498(param_1,local_d | 0x80);
    FUN_00015498(param_1,local_d);
  }
  FUN_00014ed0(param_1);
  FUN_00014978(param_1);
  return;
}


