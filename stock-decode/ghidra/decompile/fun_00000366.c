/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00000366  entry: 0x00000366
 * Size: 28 bytes   Signature: undefined FUN_00000366(void)
 */

void FUN_00000366(int param_1,char *param_2)

{
  while ((*param_2 != '\0' && (*(byte *)(param_1 + 4) < 0x7b))) {
    FUN_0001d7b4(param_1);
    param_2 = param_2 + 1;
  }
  return;
}


