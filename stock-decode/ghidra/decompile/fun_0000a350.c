/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000a350  entry: 0x0000a350
 * Size: 66 bytes   Signature: undefined FUN_0000a350(void)
 */

void FUN_0000a350(ushort param_1,int param_2)

{
  if ((short)param_1 < 0) {
    (&DAT_e000ed14)[param_1 & 0xf] = (char)(param_2 << 4);
  }
  else {
    *(char *)((short)param_1 + -0x1fff1c00) = (char)(param_2 << 4);
  }
  return;
}


