/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000a700  entry: 0x0000a700
 * Size: 546 bytes   Signature: undefined FUN_0000a700(void)
 */

int FUN_0000a700(int param_1,int param_2,int param_3,byte *param_4,int param_5,undefined4 param_6)

{
  undefined4 local_48;
  undefined2 local_44;
  undefined1 local_42;
  uint local_40;
  undefined4 local_3c;
  undefined1 auStack_3a [2];
  undefined4 local_38;
  undefined2 local_34;
  undefined1 local_32;
  uint local_30;
  undefined1 local_2c;
  undefined1 uStack_2b;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  byte *local_18;
  int local_14;
  int local_10;
  int local_c;
  
  param_4[3] = param_4[3] + 1;
  local_18 = param_4;
  local_14 = param_3;
  local_10 = param_2;
  local_c = param_1;
  FUN_00010e70(param_3,param_4,*param_4);
  local_14 = local_14 + (uint)*local_18;
  local_1c = 0;
  local_20 = 0;
  local_28 = CONCAT13(*(undefined1 *)(local_c + 0x2c),0x12410);
  local_24 = 0x100;
  FUN_00010ef0((int)&local_24 + 2,param_6);
  local_20._0_3_ = CONCAT12(*(undefined1 *)(local_c + 0x16),(undefined2)local_20);
  local_1c = CONCAT13(*(undefined1 *)(local_c + 0x26),(undefined3)local_1c);
  FUN_00010ef0((int)&local_20 + 3,(&DAT_0001b604)[*(byte *)(local_c + 0x16)]);
  local_1c = CONCAT13(*(undefined1 *)(local_c + 0x29),(undefined3)local_1c);
  FUN_00010e70(local_14,&local_28,local_28 & 0xff);
  local_14 = local_14 + (local_28 & 0xff);
  local_30 = 0x1022406;
  _local_2c = CONCAT11((char)param_5,(char)(param_5 + 7U >> 3));
  FUN_00010e70(local_14,&local_30,6);
  local_14 = local_14 + (local_30 & 0xff);
  local_32 = 0;
  local_34 = 0;
  local_38._0_3_ = CONCAT12(*(undefined1 *)(local_c + 0x19),0x507);
  if (*(char *)(local_c + 0x17) == '\0') {
    local_38 = CONCAT13(0xd,(undefined3)local_38);
  }
  else if (*(char *)(local_c + 0x17) == '\x01') {
    local_38 = CONCAT13(5,(undefined3)local_38);
  }
  else {
    local_38 = CONCAT13(9,(undefined3)local_38);
  }
  FUN_00010ed0(&local_34,*(undefined2 *)(local_10 + 10));
  local_32 = 1;
  FUN_00010e70(local_14,&local_38,local_38 & 0xff);
  local_14 = local_14 + (local_38 & 0xff);
  local_40 = 0x12508;
  local_3c = 0x200;
  FUN_00010ed0(auStack_3a);
  FUN_00010e70(local_14,&local_40,local_40 & 0xff);
  local_14 = local_14 + (local_40 & 0xff);
  if (*(char *)(local_c + 0x17) == '\x01') {
    local_48 = CONCAT13(0x11,CONCAT12(*(undefined1 *)(local_c + 0x1a),0x507));
    local_44 = 4;
    local_42 = *(undefined1 *)(local_c + 0x1d);
    FUN_00010e70(local_14,&local_48,7);
    local_14 = local_14 + (local_48 & 0xff);
    *(undefined1 *)(local_10 + 6) = 1;
  }
  else {
    *(undefined1 *)(local_10 + 6) = 0;
  }
  return local_14;
}


