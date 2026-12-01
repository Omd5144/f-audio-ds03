/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00006fd8  entry: 0x00006fd8
 * Size: 100 bytes   Signature: undefined FUN_00006fd8(void)
 */

void FUN_00006fd8(int param_1)

{
  int iVar1;
  byte local_6;
  byte local_5;
  
  for (local_5 = 0; local_5 < 4; local_5 = local_5 + 1) {
    for (local_6 = 0; local_6 < 4; local_6 = local_6 + 1) {
      iVar1 = param_1 + (uint)local_6 * 4;
      *(undefined *)(iVar1 + (uint)local_5) = (&DAT_0001b9d7)[*(byte *)(iVar1 + (uint)local_5)];
    }
  }
  return;
}


