/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00006130  entry: 0x00006130
 * Size: 32 bytes   Signature: undefined FUN_00006130(void)
 */

void FUN_00006130(uint *param_1)

{
  *param_1 = *param_1 | 1;
  do {
  } while ((*param_1 & 1) != 0);
  return;
}


