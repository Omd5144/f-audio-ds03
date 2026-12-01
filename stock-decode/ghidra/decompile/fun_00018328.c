/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00018328  entry: 0x00018328
 * Size: 28 bytes   Signature: undefined FUN_00018328(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00018328(int param_1)

{
  if (*(byte *)(_DAT_2000006c + 0x15) < *(byte *)(param_1 + 0x15)) {
    FUN_00018c30();
    return;
  }
  return;
}


