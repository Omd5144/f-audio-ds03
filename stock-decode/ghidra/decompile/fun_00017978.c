/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017978  entry: 0x00017978
 * Size: 58 bytes   Signature: undefined FUN_00017978(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00017978(undefined4 param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  if ((_DAT_e000ed04 & 0x1ff) != 0) {
    return 0xffffffff;
  }
  if (*(int *)(_DAT_2000006c + 0x28) == 0) {
    *(undefined4 *)(_DAT_2000006c + 0x1c) = 0xfffffff1;
    return 0xffffffff;
  }
  uVar1 = FUN_00017630(*(int *)(_DAT_2000006c + 0x28),param_1,param_2);
  return uVar1;
}


