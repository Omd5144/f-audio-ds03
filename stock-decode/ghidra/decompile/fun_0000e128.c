/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000e128  entry: 0x0000e128
 * Size: 136 bytes   Signature: undefined FUN_0000e128(void)
 */

int FUN_0000e128(uint param_1,int param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5)

{
  int local_30;
  undefined1 local_2c;
  undefined1 local_2b;
  byte local_2a;
  undefined1 local_29;
  undefined4 local_28;
  undefined4 local_24;
  int local_20;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  uint local_10;
  int local_c;
  
  local_10 = param_1 & 3;
  local_1c = param_4;
  local_18 = param_3;
  local_14 = param_2;
  local_20 = FUN_0000dbc0(local_10);
  if (local_20 == 0) {
    local_30 = local_14 + local_10 * 0x40000000;
    local_2c = (undefined1)local_10;
    local_2b = 3;
    local_29 = 1;
    local_2a = (byte)local_18 & 1 | 4;
    local_28 = local_1c;
    local_24 = param_5;
    local_20 = FUN_00006170(0x402a8000,&local_30);
    if (local_20 == 0) {
      local_c = FUN_0000e258(local_10);
    }
    else {
      local_c = local_20;
    }
  }
  else {
    local_c = local_20;
  }
  return local_c;
}


