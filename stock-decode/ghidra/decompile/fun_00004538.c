/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004538  entry: 0x00004538
 * Size: 52 bytes   Signature: undefined FUN_00004538(void)
 */

undefined4 FUN_00004538(int param_1,uint param_2)

{
  undefined4 local_14;
  
  if ((*(uint *)(param_1 + (param_2 >> 0x10 & 0xfff)) & 0xffff) >> 0xe == 0) {
    local_14 = FUN_000043a0();
  }
  else {
    local_14 = 0;
  }
  return local_14;
}


