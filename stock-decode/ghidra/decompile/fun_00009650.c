/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00009650  entry: 0x00009650
 * Size: 52 bytes   Signature: undefined FUN_00009650(void)
 */

undefined4 FUN_00009650(int param_1,byte *param_2)

{
  undefined4 local_4;
  
  if ((*param_2 & 0x1f) == 0) {
    *(byte *)(param_1 + 0xd7) = param_2[2] | 0x80;
    local_4 = 0;
  }
  else {
    local_4 = 0xffffffff;
  }
  return local_4;
}


