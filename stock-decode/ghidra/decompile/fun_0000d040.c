/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000d040  entry: 0x0000d040
 * Size: 110 bytes   Signature: undefined FUN_0000d040(void)
 */

void FUN_0000d040(void)

{
  uint local_c;
  
  FUN_0000d1f0();
  for (local_c = 0; local_c < 8; local_c = local_c + 1) {
    **(undefined2 **)(&DAT_0001b5a8 + local_c * 0xc) = 0xffff;
    if (**(char **)(&DAT_0001b5a4 + local_c * 0xc) != (&DAT_0001b5ad)[local_c * 0xc]) {
      FUN_00010f20(*(undefined4 *)(&DAT_0001b5a4 + local_c * 0xc));
    }
  }
  return;
}


