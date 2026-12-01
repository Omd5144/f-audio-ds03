/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000de98  entry: 0x0000de98
 * Size: 64 bytes   Signature: undefined FUN_0000de98(void)
 */

int FUN_0000de98(undefined4 param_1)

{
  int iVar1;
  byte local_d;
  undefined4 local_c;
  
  local_c = param_1;
  FUN_0000dc88(param_1,0xc0,&local_d);
  do {
    iVar1 = FUN_0000dc88(local_c,0xc0,&local_d);
    if (iVar1 != 0) {
      return iVar1;
    }
  } while ((local_d & 1) != 0);
  return 0;
}


