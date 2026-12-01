/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000266a  entry: 0x0000266a
 * Size: 14 bytes   Signature: undefined FUN_0000266a(void)
 */

void FUN_0000266a(undefined1 *param_1,int param_2,undefined1 param_3)

{
  bool bVar1;
  
  while (bVar1 = param_2 != 0, param_2 = param_2 + -1, bVar1) {
    *param_1 = param_3;
    param_1 = param_1 + 1;
  }
  return;
}


