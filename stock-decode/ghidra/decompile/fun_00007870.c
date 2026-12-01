/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007870  entry: 0x00007870
 * Size: 28 bytes   Signature: undefined FUN_00007870(void)
 */

void FUN_00007870(int param_1,byte param_2)

{
  *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) & 0xfffffffe | param_2 & 1;
  return;
}


