/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000069a8  entry: 0x000069a8
 * Size: 90 bytes   Signature: undefined FUN_000069a8(void)
 */

void FUN_000069a8(undefined4 param_1,undefined4 param_2)

{
  char local_11;
  
  FUN_00003058(10,param_1,param_2);
  local_11 = '\t';
  while( true ) {
    FUN_00006f60(param_1);
    FUN_00006fd8(param_1);
    FUN_00003058(local_11,param_1,param_2);
    if (local_11 == '\0') break;
    FUN_00006a08(param_1);
    local_11 = local_11 + -1;
  }
  return;
}


