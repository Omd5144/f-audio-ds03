/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000dab0  entry: 0x0000dab0
 * Size: 76 bytes   Signature: undefined FUN_0000dab0(void)
 */

void FUN_0000dab0(uint param_1,byte param_2)

{
  uint local_20;
  undefined1 local_1c;
  undefined1 local_1b;
  undefined1 local_1a;
  undefined1 local_19;
  undefined4 local_18;
  undefined4 local_14;
  byte local_d;
  uint local_c;
  
  local_c = param_1 & 3;
  local_20 = (uint)param_2 | param_1 << 0x1e;
  local_1c = (undefined1)local_c;
  local_1b = 0;
  local_19 = 1;
  local_1a = 10;
  local_18 = 0;
  local_14 = 0;
  local_d = param_2;
  FUN_00006170(0x402a8000,&local_20);
  return;
}


