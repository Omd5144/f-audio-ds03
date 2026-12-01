/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000c948  entry: 0x0000c948
 * Size: 276 bytes   Signature: undefined FUN_0000c948(void)
 */

int FUN_0000c948(int param_1,int param_2,int param_3,undefined4 param_4,int param_5)

{
  undefined4 uVar1;
  undefined4 local_44;
  undefined4 local_34;
  undefined2 local_30;
  undefined1 local_2e;
  undefined4 local_2c;
  undefined2 local_28;
  undefined1 local_26;
  undefined4 local_24;
  undefined4 local_20;
  undefined1 local_1c;
  undefined4 local_18;
  int local_14;
  int local_10;
  int local_c;
  
  local_26 = 0;
  local_28 = 0;
  local_2e = 0;
  local_30 = 0;
  local_34 = 0;
  local_24 = (uint)CONCAT12((char)param_4,0x409);
  *(char *)(param_2 + 4) = (char)param_4;
  local_20 = 0x50060802;
  local_1c = 0;
  local_2c = CONCAT13(2,CONCAT12(*(undefined1 *)(param_1 + 0x1e),0x507));
  uVar1 = 0x200;
  local_44 = 0x200;
  if (param_5 < 2) {
    uVar1 = 0x40;
  }
  local_18 = param_4;
  local_14 = param_3;
  local_10 = param_2;
  local_c = param_1;
  FUN_00010ed0(&local_28,uVar1);
  local_34 = CONCAT13(2,CONCAT12(*(undefined1 *)(local_c + 0x1f),0x507));
  if (param_5 < 2) {
    local_44 = 0x40;
  }
  FUN_00010ed0(&local_30,local_44);
  FUN_00010e70(local_14,&local_24,local_24 & 0xff);
  local_14 = local_14 + (local_24 & 0xff);
  FUN_00010e70(local_14,&local_2c,local_2c & 0xff);
  local_14 = local_14 + (local_2c & 0xff);
  FUN_00010e70(local_14,&local_34,local_34 & 0xff);
  return local_14 + (local_34 & 0xff);
}


