/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00002ff8  entry: 0x00002ff8
 * Size: 90 bytes   Signature: undefined FUN_00002ff8(void)
 */

void FUN_00002ff8(int param_1,int param_2,uint param_3)

{
  undefined1 auStack_28 [16];
  uint local_18;
  uint local_14;
  int local_10;
  int local_c;
  
  local_14 = param_3;
  local_10 = param_2;
  local_c = param_1;
  for (local_18 = 0; local_18 < local_14; local_18 = local_18 + 0x10) {
    FUN_00002642(auStack_28,local_10);
    FUN_000069a8(local_10,local_c);
    FUN_00009e58(local_10,local_c + 0xb0);
    FUN_00002642(local_c + 0xb0,auStack_28,0x10);
    local_10 = local_10 + 0x10;
  }
  return;
}


