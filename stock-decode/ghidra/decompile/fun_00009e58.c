/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00009e58  entry: 0x00009e58
 * Size: 58 bytes   Signature: undefined FUN_00009e58(void)
 */

void FUN_00009e58(int param_1,int param_2)

{
  uint uVar1;
  byte local_9;
  
  for (local_9 = 0; local_9 < 0x10; local_9 = local_9 + 1) {
    uVar1 = (uint)local_9;
    *(byte *)(param_1 + uVar1) = *(byte *)(param_1 + uVar1) ^ *(byte *)(param_2 + uVar1);
  }
  return;
}


