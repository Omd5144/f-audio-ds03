/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000e5e0  entry: 0x0000e5e0
 * Size: 78 bytes   Signature: undefined FUN_0000e5e0(void)
 */

undefined4 FUN_0000e5e0(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  local_1c = param_4;
  local_18 = param_3;
  local_14 = param_2;
  local_10 = param_1;
  local_20 = FUN_0000e318(param_1);
  local_34 = 0xcc;
  local_30 = local_14;
  local_2c = local_18;
  local_28 = local_1c;
  local_24 = 1;
  iVar1 = FUN_000179b8(local_20,0,&local_34,0xffffffff);
  if (iVar1 == 0) {
    local_c = local_34;
  }
  else {
    local_c = 0xffffffff;
  }
  return local_c;
}


