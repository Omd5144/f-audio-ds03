/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d484  entry: 0x0001d484
 * Size: 20 bytes   Signature: undefined FUN_0001d484(void)
 */

void FUN_0001d484(int param_1)

{
  int iVar1;
  
  for (iVar1 = 0; iVar1 != 0x2c; iVar1 = iVar1 + 1) {
    *(undefined1 *)(param_1 + iVar1) = 0;
  }
  *(undefined4 *)(param_1 + 0x24) = 0;
  return;
}


