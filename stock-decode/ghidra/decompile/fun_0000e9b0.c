/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000e9b0  entry: 0x0000e9b0
 * Size: 120 bytes   Signature: undefined FUN_0000e9b0(void)
 */

void FUN_0000e9b0(void)

{
  undefined *local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  local_c = FUN_00004108(0xb);
  local_10 = 0;
  local_14 = 0;
  local_18 = 0;
  local_1c = 0;
  local_20 = (undefined *)0x0;
  FUN_000082a0();
  DAT_200005f4 = 0;
  DAT_20000714 = DAT_200005f4;
  FUN_00009fe8();
  FUN_0000a278(0x14,0xe);
  FUN_0000a188(0x14);
  local_20 = &DAT_0001c200;
  local_1c._0_2_ = CONCAT11(8,(undefined1)local_1c);
  local_10 = CONCAT22(local_10._2_2_,0x101);
  FUN_00008378(0x40184000,&local_20,local_c);
  return;
}


