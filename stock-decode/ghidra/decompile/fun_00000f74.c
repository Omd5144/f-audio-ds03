/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00000f74  entry: 0x00000f74
 * Size: 12 bytes   Signature: undefined FUN_00000f74(void)
 */

void FUN_00000f74(undefined1 param_1)

{
  undefined4 *puVar1;
  
  puVar1 = DAT_00000f80;
  *(undefined1 *)(DAT_00000f80 + 2) = param_1;
  *puVar1 = 0;
  puVar1[1] = 0;
  return;
}


