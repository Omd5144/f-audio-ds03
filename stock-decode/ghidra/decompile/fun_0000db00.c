/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000db00  entry: 0x0000db00
 * Size: 104 bytes   Signature: undefined FUN_0000db00(void)
 */

int FUN_0000db00(uint param_1,byte param_2,undefined1 *param_3)

{
  int iVar1;
  uint local_28;
  undefined1 local_24;
  undefined1 local_23;
  undefined1 local_22;
  undefined1 local_21;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined1 local_18 [4];
  undefined1 *local_14;
  byte local_d;
  uint local_c;
  
  local_c = param_1 & 3;
  local_28 = (uint)param_2 | param_1 << 0x1e;
  local_24 = (undefined1)local_c;
  local_23 = 2;
  local_21 = 1;
  local_22 = 0xc;
  local_20 = local_18;
  local_1c = 1;
  local_14 = param_3;
  local_d = param_2;
  iVar1 = FUN_00006170(0x402a8000,&local_28);
  if ((local_14 != (undefined1 *)0x0) && (iVar1 == 0)) {
    *local_14 = local_18[0];
  }
  return iVar1;
}


