/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00010ef0  entry: 0x00010ef0
 * Size: 44 bytes   Signature: undefined FUN_00010ef0(void)
 */

void FUN_00010ef0(undefined1 *param_1,undefined4 param_2)

{
  undefined1 uStack_5;
  
  *param_1 = (char)param_2;
  param_1[1] = (char)((uint)param_2 >> 8);
  param_1[2] = (char)((uint)param_2 >> 0x10);
  uStack_5 = (undefined1)((uint)param_2 >> 0x18);
  param_1[3] = uStack_5;
  return;
}


