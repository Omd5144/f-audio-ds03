/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00018348  entry: 0x00018348
 * Size: 38 bytes   Signature: undefined FUN_00018348(void)
 */

void FUN_00018348(int param_1,int param_2)

{
  if (param_2 == 0) {
    if (param_1 != 0) {
      if (*(char *)(param_1 + 0x15) != *(char *)(param_1 + 0x16)) {
        FUN_00018188();
        return;
      }
    }
  }
  else {
    if (*(byte *)(param_1 + 0x15) <= *(byte *)(param_2 + 0x15)) {
      return;
    }
    FUN_00018c30();
  }
  return;
}


