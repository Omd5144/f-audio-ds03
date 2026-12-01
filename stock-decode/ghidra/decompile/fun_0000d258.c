/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000d258  entry: 0x0000d258
 * Size: 52 bytes   Signature: undefined FUN_0000d258(void)
 */

undefined4 FUN_0000d258(undefined1 param_1,undefined1 param_2)

{
  int iVar1;
  undefined4 local_c;
  
  iVar1 = FUN_0000f6f8();
  if (iVar1 == 0) {
    local_c = FUN_0000e8c8(3,0x90,param_1,param_2);
  }
  else {
    local_c = 0;
  }
  return local_c;
}


