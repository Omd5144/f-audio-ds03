/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00012bf0  entry: 0x00012bf0
 * Size: 76 bytes   Signature: undefined FUN_00012bf0(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00012bf0(uint *param_1)

{
  uint uVar1;
  int local_c;
  
  uVar1 = *param_1;
  if (uVar1 < _DAT_400e9020) {
    local_c = _DAT_400e9020 - uVar1;
  }
  else {
    local_c = (_DAT_400e9020 - _DAT_400e902c) - uVar1;
  }
  *param_1 = _DAT_400e9020;
  return local_c;
}


