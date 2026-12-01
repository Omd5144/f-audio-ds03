/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000113b8  entry: 0x000113b8
 * Size: 90 bytes   Signature: undefined FUN_000113b8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000113b8(byte param_1)

{
  uint uVar1;
  
  if ((int)(_DAT_40184018 * 0x200) < 0) {
    uVar1 = (uint)DAT_20000714;
    DAT_20000714 = DAT_20000714 + 1;
    *(byte *)(uVar1 + 0x20000608) = param_1;
  }
  else {
    _DAT_40184018 = _DAT_40184018 | 0x400000;
    _DAT_4018401c = (uint)param_1;
  }
  return;
}


