/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000dd60  entry: 0x0000dd60
 * Size: 94 bytes   Signature: undefined FUN_0000dd60(void)
 */

void FUN_0000dd60(uint param_1,uint param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5
                 )

{
  uint local_28;
  undefined1 local_24;
  undefined1 local_23;
  byte local_22;
  undefined1 local_21;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  uint local_10;
  uint local_c;
  
  local_c = param_1 & 3;
  local_28 = param_2 & 0x7ff | param_1 << 0x1e;
  local_24 = (undefined1)local_c;
  local_23 = 2;
  local_21 = 1;
  local_22 = (byte)param_3 & 1 | 6;
  local_1c = param_5;
  local_20 = param_4;
  local_18 = param_4;
  local_14 = param_3;
  local_10 = param_2;
  FUN_00006170(0x402a8000,&local_28);
  return;
}


