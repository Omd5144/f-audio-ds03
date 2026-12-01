/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00008b90  entry: 0x00008b90
 * Size: 244 bytes   Signature: undefined FUN_00008b90(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_00008b90(char param_1,undefined4 param_2)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  undefined1 local_15;
  
  uVar2 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar2 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  if ((int)(_DAT_401f4000 * 0x800000) < 0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((uVar2 & 1) == 1);
    }
    FUN_00018e44(s_OCOTP_is_Busy__0001c695);
    local_15 = 0;
  }
  else {
    while ((int)(_DAT_401f4000 * 0x400000) < 0) {
      _DAT_401f4008 = 0x200;
      _DAT_401f400c = 0x200;
    }
    uVar3 = (uint)param_1;
    _DAT_401f4000 = uVar3 | 0x3e770000;
    do {
    } while ((int)(uVar3 * 0x800000) < 0);
    _DAT_401f4004 = 0x400;
    do {
    } while ((int)(uVar3 * 0x800000) < 0);
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((uVar2 & 1) == 1);
    }
    local_15 = 1;
    _DAT_401f4020 = param_2;
  }
  return local_15;
}


