/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00005260  entry: 0x00005260
 * Size: 64 bytes   Signature: undefined FUN_00005260(void)
 */

void FUN_00005260(int param_1,undefined4 param_2,byte param_3)

{
  ushort uStack_6;
  
  uStack_6 = (ushort)((uint)param_2 >> 0x10);
  if ((param_3 & 1) == 0) {
    *(undefined4 *)((uStack_6 & 0xfff) + param_1 + 8) = 0x10000;
  }
  else {
    *(undefined4 *)((uStack_6 & 0xfff) + param_1 + 4) = 0x10000;
  }
  return;
}


