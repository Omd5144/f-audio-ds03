/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000da00  entry: 0x0000da00
 * Size: 176 bytes   Signature: undefined FUN_0000da00(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000da00(void)

{
  int iVar1;
  
  DAT_400e801f = 1;
  if ((int)((uint)_DAT_400e903c * 0x1000000) < 0) {
    DAT_400e801c = 1;
  }
  _DAT_200002f0 = _DAT_200002f0 + 1;
  if ((_DAT_200002e8 != (code *)0x0) &&
     (iVar1 = (*_DAT_200002e8)(_DAT_400e903e >> 1 < _DAT_400e9036), iVar1 == 0)) {
    _DAT_200002e8 = (code *)0x0;
  }
  return;
}


