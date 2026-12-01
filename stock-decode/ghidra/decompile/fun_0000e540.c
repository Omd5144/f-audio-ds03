/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000e540  entry: 0x0000e540
 * Size: 154 bytes   Signature: undefined FUN_0000e540(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000e540(undefined4 param_1)

{
  uint uVar1;
  uint local_14;
  
  local_14 = _DAT_401b8000 & 0x20600 ^ 0x200;
  FUN_00011120(local_14,param_1,0);
  do {
    do {
      do {
        FUN_000188a0(100);
      } while ((_DAT_401b8000 & 0x20600 ^ 0x200) == local_14);
      FUN_000188a0(500);
      uVar1 = _DAT_401b8000 & 0x20600 ^ 0x200;
    } while (uVar1 == local_14);
    FUN_00011120(uVar1,param_1,local_14);
    local_14 = uVar1;
  } while( true );
}


