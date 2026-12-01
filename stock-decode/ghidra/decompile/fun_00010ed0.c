/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00010ed0  entry: 0x00010ed0
 * Size: 32 bytes   Signature: undefined FUN_00010ed0(void)
 */

void FUN_00010ed0(undefined1 *param_1,undefined2 param_2)

{
  undefined1 local_6;
  undefined1 uStack_5;
  
  local_6 = (undefined1)param_2;
  *param_1 = local_6;
  uStack_5 = (undefined1)((ushort)param_2 >> 8);
  param_1[1] = uStack_5;
  return;
}


