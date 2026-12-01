/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007f40  entry: 0x00007f40
 * Size: 76 bytes   Signature: undefined FUN_00007f40(void)
 */

int FUN_00007f40(undefined4 param_1)

{
  int iVar1;
  int local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  local_c = param_1;
  do {
    local_10 = 0;
    FUN_00007900(local_c,0,&local_18);
    local_18 = 4 - local_18;
    local_14 = FUN_00007938(local_c);
    iVar1 = FUN_000077a8(local_c,local_14);
    if (iVar1 != 0) {
      return iVar1;
    }
  } while (local_18 == 0);
  return 0;
}


