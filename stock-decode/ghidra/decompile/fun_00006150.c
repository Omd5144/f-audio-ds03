/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00006150  entry: 0x00006150
 * Size: 32 bytes   Signature: undefined FUN_00006150(void)
 */

void FUN_00006150(uint *param_1)

{
  *param_1 = *param_1 | 1;
  do {
  } while ((*param_1 & 1) != 0);
  return;
}


