/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000e000  entry: 0x0000e000
 * Size: 138 bytes   Signature: undefined FUN_0000e000(void)
 */

int FUN_0000e000(uint param_1,uint param_2)

{
  int local_2c;
  undefined1 local_28;
  undefined1 local_27;
  undefined1 local_26;
  undefined1 local_25;
  uint *local_24;
  undefined4 local_20;
  uint local_1c;
  int local_18;
  uint local_14;
  uint local_10;
  int local_c;
  
  local_10 = param_1 & 3;
  local_14 = param_2;
  local_18 = FUN_0000dbc0(local_10);
  if (local_18 == 0) {
    local_1c = ((local_14 & 0xffffff) >> 0x10) + (local_14 & 0xff00) | (local_14 & 0xff) << 0x10;
    local_2c = local_10 * 0x40000000 + 0x20;
    local_28 = (undefined1)local_10;
    local_27 = 3;
    local_25 = 1;
    local_26 = 0xb;
    local_24 = &local_1c;
    local_20 = 3;
    local_18 = FUN_00006170(0x402a8000,&local_2c);
    if (local_18 == 0) {
      local_c = FUN_0000e258(local_10);
    }
    else {
      local_c = local_18;
    }
  }
  else {
    local_c = local_18;
  }
  return local_c;
}


