/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001b7d6  entry: 0x0001b7d6
 * Size: 40 bytes   Signature: undefined FUN_0001b7d6(void)
 */

longlong FUN_0001b7d6(undefined4 param_1,uint param_2)

{
  uint uVar1;
  
  uVar1 = (DAT_200002d5 & 0x3f) >> 4;
  if (uVar1 == 0) {
    param_2 = param_2 << 2;
  }
  else if (uVar1 == 1) {
    param_2 = param_2 << 1;
  }
  return (ulonglong)param_2 << 0x20;
}


