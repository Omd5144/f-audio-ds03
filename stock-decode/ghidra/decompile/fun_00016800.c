/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00016800  entry: 0x00016800
 * Size: 50 bytes   Signature: undefined FUN_00016800(void)
 */

void FUN_00016800(int param_1,undefined4 param_2)

{
  undefined4 local_10;
  int local_c;
  
  local_10 = param_2;
  local_c = param_1;
  FUN_00010e70(*(int *)(param_1 + 0xe0) + 1,&local_10,4);
  FUN_00015020(local_c,0x81,*(undefined4 *)(local_c + 0xe0),0x41);
  *(undefined4 *)(local_c + 0xfc) = 0;
  return;
}


