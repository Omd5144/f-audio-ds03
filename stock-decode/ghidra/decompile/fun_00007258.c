/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007258  entry: 0x00007258
 * Size: 54 bytes   Signature: undefined FUN_00007258(void)
 */

undefined4 FUN_00007258(undefined4 param_1)

{
  uint uVar1;
  undefined4 local_10;
  
  local_10 = 0;
  uVar1 = FUN_00007938(param_1);
  if (((int)((uVar1 >> 0x18) * 0x40000000) < 0) && ((uVar1 & 0x1000000) == 0)) {
    local_10 = 900;
  }
  return local_10;
}


