/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000ed50  entry: 0x0000ed50
 * Size: 92 bytes   Signature: undefined FUN_0000ed50(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000ed50(void)

{
  undefined4 uVar1;
  undefined1 auStack_58 [21];
  undefined1 local_43;
  undefined4 local_24;
  undefined4 local_20;
  undefined *local_1c;
  undefined1 local_18;
  char *local_14;
  
  _DAT_2000006c = auStack_58;
  local_24 = 0x200000bc;
  local_20 = 0x214;
  local_1c = &DAT_000187f1;
  local_18 = 0xf;
  local_14 = s_System_IDLE_0000edac;
  local_43 = 0x10;
  uVar1 = FUN_0000cc78(&local_24,0,1);
  FUN_00017ca0();
  _DAT_2000006c = (undefined1 *)uVar1;
  uVar1 = FUN_0000cc28();
  FUN_00017ca0();
  _DAT_2000006c = (undefined1 *)uVar1;
  return;
}


