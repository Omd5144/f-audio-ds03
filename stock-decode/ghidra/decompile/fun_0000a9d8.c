/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000a9d8  entry: 0x0000a9d8
 * Size: 52 bytes   Signature: undefined FUN_0000a9d8(void)
 */

byte FUN_0000a9d8(undefined2 param_1)

{
  byte local_3;
  char cStack_1;
  
  cStack_1 = (char)((ushort)param_1 >> 8);
  local_3 = 1 - cStack_1;
  if (0x80 < local_3) {
    local_3 = 0x80;
  }
  return local_3;
}


