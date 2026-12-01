/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000065c0  entry: 0x000065c0
 * Size: 132 bytes   Signature: undefined FUN_000065c0(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000065c0(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = _DAT_401b8018 & 0xe;
  if ((uVar1 != 0) && (uVar2 = ~_DAT_401b8000 & 0xe, _DAT_401b8018 = uVar1, uVar2 != _DAT_20000314))
  {
    _DAT_401b8014 = _DAT_401b8014 & 0xfffffff1;
    FUN_000179b8(_DAT_20000710,1,uVar2,0);
    _DAT_20000314 = uVar2;
  }
  return;
}


