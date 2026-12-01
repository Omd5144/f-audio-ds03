/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000dbd8  entry: 0x0000dbd8
 * Size: 90 bytes   Signature: undefined FUN_0000dbd8(void)
 */

void FUN_0000dbd8(uint param_1,byte param_2,uint param_3)

{
  uint local_28;
  uint local_24;
  undefined1 local_20;
  undefined1 local_1f;
  undefined1 local_1e;
  undefined1 local_1d;
  undefined1 *local_1c;
  undefined4 local_18;
  uint local_14;
  byte local_d;
  uint local_c;
  
  local_1c = (undefined1 *)&local_28;
  local_c = param_1 & 3;
  local_28 = ((param_3 >> 0xb) << 0x18 | (param_3 >> 0x13 & 0xff) << 0x10 | (param_3 >> 0x1b) << 8)
             >> 8;
  local_24 = (uint)param_2 | param_1 << 0x1e;
  local_20 = (undefined1)local_c;
  local_1f = 3;
  local_1d = 1;
  local_1e = 0xb;
  local_18 = 3;
  local_14 = param_3;
  local_d = param_2;
  FUN_00006170(0x402a8000,&local_24);
  return;
}


