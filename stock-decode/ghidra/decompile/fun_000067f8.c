/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000067f8  entry: 0x000067f8
 * Size: 58 bytes   Signature: undefined FUN_000067f8(void)
 */

void FUN_000067f8(int param_1,uint param_2,byte param_3)

{
  if ((param_3 & 1) == 0) {
    *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) & ~(param_2 & 0xfffff000);
  }
  else {
    *(uint *)(param_1 + 4) = *(uint *)(param_1 + 4) | param_2 & 0xfffff000;
  }
  return;
}


