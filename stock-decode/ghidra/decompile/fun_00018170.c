/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00018170  entry: 0x00018170
 * Size: 20 bytes   Signature: undefined FUN_00018170(void)
 */

void FUN_00018170(int param_1)

{
  if (param_1 != 0) {
    if (*(char *)(param_1 + 0x15) == *(char *)(param_1 + 0x16)) {
      return;
    }
    FUN_00018188();
  }
  return;
}


