/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000de38  entry: 0x0000de38
 * Size: 94 bytes   Signature: undefined FUN_0000de38(void)
 */

void FUN_0000de38(uint param_1,undefined1 param_2,undefined1 param_3)

{
  int local_24;
  undefined1 local_20;
  undefined1 local_1f;
  undefined1 local_1e;
  undefined1 local_1d;
  uint *local_1c;
  undefined4 local_18;
  uint local_14;
  undefined1 local_e;
  undefined1 local_d;
  uint local_c;
  
  local_14 = (uint)CONCAT11(param_3,param_2);
  local_c = param_1 & 3;
  local_24 = param_1 * 0x40000000 + 0x1f;
  local_20 = (undefined1)local_c;
  local_1f = 3;
  local_1d = 1;
  local_1e = 0xb;
  local_1c = &local_14;
  local_18 = 2;
  local_e = param_3;
  local_d = param_2;
  FUN_00006170(0x402a8000,&local_24);
  return;
}


