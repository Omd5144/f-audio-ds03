/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000a928  entry: 0x0000a928
 * Size: 170 bytes   Signature: undefined FUN_0000a928(void)
 */

int FUN_0000a928(int param_1,int param_2,int param_3)

{
  uint local_2c [2];
  undefined1 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  int local_14;
  int local_10;
  int local_c;
  
  local_20 = (uint)CONCAT12(*(undefined1 *)(param_2 + 5),0x409);
  local_1c = 0x101fe00;
  local_18 = *(undefined1 *)(param_1 + 0x2b);
  local_2c[0] = 0xfa072109;
  local_24 = 1;
  local_2c[1] = 0x10004000;
  local_14 = param_3;
  local_10 = param_2;
  local_c = param_1;
  FUN_00010e70(param_3,&local_20,local_20 & 0xff);
  local_14 = local_14 + (local_20 & 0xff);
  FUN_00010e70(local_14,local_2c,local_2c[0] & 0xff);
  return local_14 + (local_2c[0] & 0xff);
}


