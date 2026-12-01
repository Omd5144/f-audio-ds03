/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000cab8  entry: 0x0000cab8
 * Size: 218 bytes   Signature: undefined FUN_0000cab8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_0000cab8(undefined4 param_1)

{
  undefined1 auStack_100 [192];
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined1 local_9;
  
  local_20 = 0x19751203;
  local_1c = 0x20010616;
  local_18 = 0x19800220;
  local_14 = 0x19761024;
  local_30 = 0xaf73965f;
  local_2c = 0xfa9012b5;
  local_28 = 0x605b819c;
  local_24 = 0x5654789d;
  local_10 = param_1;
  FUN_00002642(&local_40,param_1);
  FUN_00002a30(auStack_100,&local_20,&local_30);
  FUN_00002ff8(auStack_100,&local_40,0x10);
  if ((((local_40 == _DAT_401f4410) && (local_3c == _DAT_401f4420)) && (local_38 == _DAT_401f4430))
     && (local_34 == _DAT_401f4440)) {
    local_9 = 1;
  }
  else {
    local_9 = 0;
  }
  return local_9;
}


