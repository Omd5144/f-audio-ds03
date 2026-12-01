/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000126c  entry: 0x0000126c
 * Size: 108 bytes   Signature: undefined FUN_0000126c(void)
 */

undefined4 FUN_0000126c(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  int iVar1;
  byte bVar2;
  undefined4 uStack_18;
  
  uStack_18 = param_4;
  iVar1 = FUN_000011fc((int)&uStack_18 + 3);
  if (iVar1 == 0) {
    uStack_18 = CONCAT13(100,(undefined3)uStack_18);
    FUN_00001230(param_1,100);
  }
  iVar1 = DAT_000012d8;
  bVar2 = uStack_18._3_1_;
  if (0x80 < uStack_18._3_1_) {
    FUN_00001230(param_1);
    bVar2 = 0x80;
  }
  FUN_000012dc(bVar2);
  FUN_00000604();
  *(undefined2 *)(param_1 + 0x13) = 0x100;
  *(byte *)(param_1 + 0x12) = bVar2;
  *(undefined2 *)(param_1 + 0x10) = *(undefined2 *)(iVar1 + 0x55);
  return 1;
}


