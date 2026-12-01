/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000dcf8  entry: 0x0000dcf8
 * Size: 100 bytes   Signature: undefined FUN_0000dcf8(void)
 */

int FUN_0000dcf8(uint param_1,undefined4 *param_2)

{
  int iVar1;
  int local_24;
  undefined1 local_20;
  undefined1 local_1f;
  undefined1 local_1e;
  undefined1 local_1d;
  undefined4 *local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 *local_10;
  uint local_c;
  
  local_c = param_1 & 3;
  local_24 = param_1 * 0x40000000 + 0x9f00;
  local_20 = (undefined1)local_c;
  local_1f = 2;
  local_1d = 1;
  local_1e = 0xd;
  local_1c = &local_14;
  local_18 = 4;
  local_10 = param_2;
  iVar1 = FUN_00006170(0x402a8000,&local_24);
  if ((local_10 != (undefined4 *)0x0) && (iVar1 == 0)) {
    *local_10 = local_14;
  }
  return iVar1;
}


