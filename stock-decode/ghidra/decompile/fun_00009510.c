/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00009510  entry: 0x00009510
 * Size: 62 bytes   Signature: undefined FUN_00009510(void)
 */

undefined4 FUN_00009510(int param_1,byte *param_2,undefined4 *param_3)

{
  undefined4 local_4;
  
  if (((int)((uint)*param_2 * 0x1000000) < 0) && ((*param_2 & 0x1f) == 0)) {
    *(undefined1 *)*param_3 = *(undefined1 *)(param_1 + 0xdb);
    local_4 = 1;
  }
  else {
    local_4 = 0xffffffff;
  }
  return local_4;
}


