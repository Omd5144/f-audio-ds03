/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000a428  entry: 0x0000a428
 * Size: 724 bytes   Signature: undefined FUN_0000a428(void)
 */

int FUN_0000a428(int param_1,int param_2,int param_3,int param_4,byte *param_5,int param_6,
                int param_7,int param_8)

{
  undefined1 uVar1;
  undefined4 local_58;
  undefined2 local_54;
  undefined1 local_52;
  undefined4 local_50;
  undefined4 local_4c;
  undefined1 local_48;
  uint local_44;
  undefined2 local_40;
  undefined1 local_3e;
  undefined4 local_3c;
  undefined4 local_38;
  undefined1 local_34;
  int local_30;
  char local_2c;
  undefined1 uStack_2b;
  undefined1 uStack_2a;
  undefined1 uStack_29;
  undefined1 local_28;
  undefined1 uStack_27;
  undefined1 uStack_26;
  char cStack_25;
  undefined2 local_24;
  undefined1 local_22;
  undefined4 local_20;
  undefined2 local_1c;
  undefined1 local_1a;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  
  param_5[3] = param_5[3] + 1;
  local_18 = param_4;
  local_14 = param_3;
  local_10 = param_2;
  local_c = param_1;
  FUN_00010e70(param_4,param_5,*param_5);
  local_18 = local_18 + (uint)*param_5;
  local_1a = 0;
  local_20 = CONCAT13(*(undefined1 *)(local_10 + 0x2c),0x12407);
  local_1c = 1;
  FUN_00010ed0((int)&local_1c + 1);
  FUN_00010e70(local_18,&local_20,local_20 & 0xff);
  local_18 = local_18 + (local_20 & 0xff);
  local_22 = 0;
  local_24 = 0;
  _local_2c = CONCAT13(1,CONCAT12(2,CONCAT11(0x24,(char)param_7 + (char)(param_7 << 1) + '\b')));
  _local_28 = CONCAT13((char)param_7,
                       CONCAT12((char)param_6,
                                CONCAT11((char)(param_6 + 7U >> 3),*(undefined1 *)(local_10 + 0x16))
                               ));
  FUN_00010e70(local_18,&local_2c,8);
  local_18 = local_18 + 8;
  for (local_30 = 0; local_30 < param_7; local_30 = local_30 + 1) {
    FUN_00010e70(local_18,param_8 + local_30 * 4,3);
    local_18 = local_18 + 3;
  }
  local_34 = 0;
  local_38 = 0;
  local_3c._0_3_ = CONCAT12(*(undefined1 *)(local_10 + 0x19),0x509);
  if (*(char *)(local_10 + 0x17) == '\0') {
    local_3c = CONCAT13(0xd,(undefined3)local_3c);
  }
  else if (*(char *)(local_10 + 0x17) == '\x01') {
    local_3c = CONCAT13(5,(undefined3)local_3c);
  }
  else {
    local_3c = CONCAT13(9,(undefined3)local_3c);
  }
  FUN_00010ed0(&local_38,*(undefined2 *)(local_14 + 10));
  uVar1 = 4;
  if (local_c < 2) {
    uVar1 = 1;
  }
  local_38 = (uint)CONCAT12(uVar1,(undefined2)local_38);
  if (*(char *)(local_10 + 0x17) == '\x01') {
    local_34 = *(undefined1 *)(local_10 + 0x1a);
  }
  else {
    local_34 = 0;
  }
  FUN_00010e70(local_18,&local_3c,local_3c & 0xff);
  local_18 = local_18 + (local_3c & 0xff);
  local_3e = 0;
  local_44 = 0x1012507;
  local_40 = 0;
  FUN_00010ed0((int)&local_40 + 1);
  FUN_00010e70(local_18,&local_44,local_44 & 0xff);
  local_18 = local_18 + (local_44 & 0xff);
  *(undefined1 *)(local_14 + 6) = 0;
  if (*(char *)(local_10 + 0x17) == '\x01') {
    local_48 = 0;
    local_4c = 0;
    local_50 = CONCAT13(0x15,CONCAT12(*(undefined1 *)(local_10 + 0x1a),0x509));
    FUN_00010ed0(&local_4c,*(undefined1 *)(local_14 + 7));
    local_4c = CONCAT13(*(undefined1 *)(local_10 + 0x1d),CONCAT12(1,(undefined2)local_4c));
    local_48 = 0;
    FUN_00010e70(local_18,&local_50,local_50 & 0xff);
    local_18 = local_18 + (local_50 & 0xff);
    *(undefined1 *)(local_14 + 6) = 1;
  }
  else if (1 < *(byte *)(local_10 + 0x17)) {
    local_52 = 0;
    local_54 = 0;
    local_58 = CONCAT13(0x11,CONCAT12(*(undefined1 *)(local_10 + 0x1a),0x507));
    FUN_00010ed0(&local_54);
    local_52 = 0;
    FUN_00010e70(local_18,&local_58,local_58 & 0xff);
    local_18 = local_18 + (local_58 & 0xff);
  }
  return local_18;
}


