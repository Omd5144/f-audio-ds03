/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000e2d8  entry: 0x0000e2d8
 * Size: 46 bytes   Signature: undefined FUN_0000e2d8(void)
 */

void FUN_0000e2d8(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = *(int *)(param_1 + 4);
  uVar2 = *(undefined4 *)(iVar1 + 0x24);
  FUN_00017ea8(iVar1,1);
  *(undefined4 *)(param_1 + 4) = uVar2;
  *(int *)(param_1 + 8) = iVar1;
  *(undefined4 *)(param_1 + 0xc) = 1;
  FUN_00018850(iVar1,param_1);
  FUN_00018348(iVar1,*(undefined4 *)(param_1 + 4));
  return;
}


