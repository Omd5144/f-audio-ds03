/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000fbb0  entry: 0x0000fbb0
 * Size: 118 bytes   Signature: undefined FUN_0000fbb0(void)
 */

undefined1 FUN_0000fbb0(undefined4 *param_1,undefined1 param_2)

{
  int iVar1;
  int local_18;
  
  local_18 = 0;
  while( true ) {
    if (*(int *)(local_18 * 8 + 0x20000008) == 0) {
      return 0;
    }
    iVar1 = FUN_000111d0(*(undefined4 *)(local_18 * 8 + 0x20000008),*param_1);
    if (iVar1 == 0) break;
    local_18 = local_18 + 1;
  }
  (**(code **)(local_18 * 8 + 0x2000000c))(param_1,param_2);
  return 1;
}


