/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000010bc  entry: 0x000010bc
 * Size: 22 bytes   Signature: undefined FUN_000010bc(void)
 */

void FUN_000010bc(int param_1,undefined4 param_2)

{
  if (*(char *)(param_1 + 0xd) == '\0') {
    (*DAT_000010d4)(param_2);
    *(undefined1 *)(param_1 + 0xd) = 8;
    return;
  }
  return;
}


