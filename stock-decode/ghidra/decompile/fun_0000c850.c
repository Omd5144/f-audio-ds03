/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000c850  entry: 0x0000c850
 * Size: 246 bytes   Signature: undefined FUN_0000c850(void)
 */

int FUN_0000c850(int param_1,undefined1 *param_2,int param_3,undefined4 param_4)

{
  byte local_38 [3];
  undefined1 local_35;
  undefined1 auStack_34 [2];
  undefined1 local_32;
  uint local_30;
  undefined4 local_2c;
  undefined1 uStack_29;
  undefined1 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 local_1c;
  undefined4 local_18;
  int local_14;
  undefined1 *local_10;
  int local_c;
  
  local_24 = (uint)CONCAT12((char)param_4,0x409);
  *param_2 = (char)param_4;
  local_35 = 3;
  local_20 = 0x301;
  local_1c = *(undefined1 *)(param_1 + 0x2a);
  local_28 = 0;
  local_30 = 0x1002109;
  local_2c = 0x220100;
  local_18 = param_4;
  local_14 = param_3;
  local_10 = param_2;
  local_c = param_1;
  FUN_00010ed0(&uStack_29,*(undefined2 *)(param_1 + 10),0x21,local_1c,3);
  local_38[0] = 7;
  local_38[1] = 5;
  local_38[2] = *(undefined1 *)(local_c + 0x18);
  FUN_00010ed0(auStack_34,1);
  local_32 = 0x19;
  FUN_00010e70(local_14,&local_24,local_24 & 0xff);
  local_14 = local_14 + (local_24 & 0xff);
  FUN_00010e70(local_14,&local_30,local_30 & 0xff);
  local_14 = local_14 + (local_30 & 0xff);
  FUN_00010e70(local_14,local_38,local_38[0]);
  return local_14 + (uint)local_38[0];
}


