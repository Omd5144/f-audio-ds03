/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000e258  entry: 0x0000e258
 * Size: 50 bytes   Signature: undefined FUN_0000e258(void)
 */

int FUN_0000e258(undefined4 param_1)

{
  int iVar1;
  byte local_11;
  undefined4 local_10;
  undefined4 local_c;
  
  local_c = param_1;
  while ((iVar1 = FUN_0000e230(local_c,0,&local_11), iVar1 == 0 && ((local_11 & 1) != 0))) {
    local_10 = 0;
  }
  return iVar1;
}


