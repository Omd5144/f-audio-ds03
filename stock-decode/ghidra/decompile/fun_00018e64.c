/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00018e64  entry: 0x00018e64
 * Size: 34 bytes   Signature: undefined FUN_00018e64(void)
 */

undefined4 FUN_00018e64(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 uVar1;
  undefined4 uStack_10;
  undefined4 local_c;
  undefined4 uStack_8;
  undefined4 uStack_4;
  
  uStack_10 = param_1;
  local_c = param_2;
  uStack_8 = param_3;
  uStack_4 = param_4;
  uVar1 = FUN_0001902c(param_2,&uStack_8,&uStack_10,DAT_00018e88);
  FUN_0001975a(0,&uStack_10);
  return uVar1;
}


