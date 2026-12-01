/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000e090  entry: 0x0000e090
 * Size: 112 bytes   Signature: undefined FUN_0000e090(void)
 */

int FUN_0000e090(uint param_1,undefined2 *param_2)

{
  int iVar1;
  int local_28;
  undefined1 local_24;
  undefined1 local_23;
  undefined1 local_22;
  undefined1 local_21;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined1 local_18 [3];
  undefined1 uStack_15;
  undefined1 local_14;
  undefined2 *local_10;
  uint local_c;
  
  local_c = param_1 & 3;
  local_28 = param_1 * 0x40000000 + 0x90;
  local_24 = (undefined1)local_c;
  local_23 = 2;
  local_21 = 1;
  local_22 = 0xc;
  local_20 = local_18;
  local_1c = 5;
  local_10 = param_2;
  iVar1 = FUN_00006170(0x402a8000,&local_28);
  if ((local_10 != (undefined2 *)0x0) && (iVar1 == 0)) {
    *local_10 = CONCAT11(local_14,uStack_15);
  }
  return iVar1;
}


