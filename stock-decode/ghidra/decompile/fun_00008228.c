/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00008228  entry: 0x00008228
 * Size: 118 bytes   Signature: undefined FUN_00008228(void)
 */

void FUN_00008228(int param_1,uint param_2)

{
  *(uint *)(param_1 + 0x10) =
       *(uint *)(param_1 + 0x10) | (param_2 & 0x80) << 8 | (param_2 & 0x40) << 8;
  *(uint *)(param_1 + 0x28) = *(uint *)(param_1 + 0x28) & 0xfffcffff | param_2 & 0x300;
  *(uint *)(param_1 + 0x18) = *(uint *)(param_1 + 0x18) | param_2 & 0xff0c000;
  return;
}


