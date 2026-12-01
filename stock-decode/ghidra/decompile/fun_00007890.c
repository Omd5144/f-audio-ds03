/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007890  entry: 0x00007890
 * Size: 20 bytes   Signature: undefined FUN_00007890(void)
 */

void FUN_00007890(int param_1,uint param_2)

{
  *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) | param_2;
  return;
}


