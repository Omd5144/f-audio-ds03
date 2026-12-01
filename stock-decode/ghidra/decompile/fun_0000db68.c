/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000db68  entry: 0x0000db68
 * Size: 88 bytes   Signature: undefined FUN_0000db68(void)
 */

void FUN_0000db68(uint param_1,byte param_2,byte param_3)

{
  uint local_24;
  undefined1 local_20;
  undefined1 local_1f;
  undefined1 local_1e;
  undefined1 local_1d;
  uint *local_1c;
  undefined4 local_18;
  uint local_14;
  byte local_e;
  byte local_d;
  uint local_c;
  
  local_14 = (uint)param_3;
  local_c = param_1 & 3;
  local_24 = (uint)param_2 | param_1 << 0x1e;
  local_20 = (undefined1)local_c;
  local_1f = 3;
  local_1d = 1;
  local_1e = 0xb;
  local_1c = &local_14;
  local_18 = 1;
  local_e = param_3;
  local_d = param_2;
  FUN_00006170(0x402a8000,&local_24);
  return;
}


