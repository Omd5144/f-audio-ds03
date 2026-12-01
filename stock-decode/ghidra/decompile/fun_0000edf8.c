/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000edf8  entry: 0x0000edf8
 * Size: 180 bytes   Signature: undefined FUN_0000edf8(void)
 */

void FUN_0000edf8(void)

{
  ushort uVar1;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined1 auStack_3c [3];
  undefined1 local_39;
  undefined1 local_c;
  undefined1 local_b;
  
  FUN_000059a0();
  local_c = 1;
  local_b = 1;
  local_39 = 0;
  FUN_00005b30(0x402a8000,auStack_3c);
  local_40 = 0;
  local_44 = 0;
  local_48 = 0;
  local_4c = 0;
  local_50 = 0;
  local_54 = 0;
  local_58 = 0;
  local_5c = 0;
  local_5c = FUN_00004108();
  local_54 = 0x40000;
  uVar1 = (ushort)local_50;
  local_50 = CONCAT22(2,uVar1 & 0xff00);
  local_4c = CONCAT13(local_4c._3_1_,0x10303);
  local_48 = CONCAT13(1,(undefined3)local_48);
  local_44 = 1;
  FUN_00005f70(0x402a8000);
  FUN_00005f70(0x402a8000,&local_5c,1);
  FUN_00006330(0x402a8000,0,&DAT_0001b674,0x40);
  FUN_00006150(0x402a8000);
  return;
}


