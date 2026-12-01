/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017798  entry: 0x00017798
 * Size: 114 bytes   Signature: undefined FUN_00017798(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00017798(int param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  iVar1 = *(int *)(param_1 + 4);
  iVar3 = *(int *)(param_1 + 0xc);
  iVar6 = *(int *)(param_1 + 0x10);
  iVar5 = *(int *)(param_1 + 0x14);
  uVar4 = _DAT_2000006c;
  if ((_DAT_e000ed04 & 0x1ff) != 0) {
    uVar4 = 0;
  }
  if (param_4 == 0) {
    uVar4 = 0;
  }
  iVar2 = *(int *)(param_1 + 8) + iVar5 * 0x10;
  *(undefined4 *)(*(int *)(param_1 + 8) + iVar5 * 0x10) = uVar4;
  *(undefined4 *)(iVar2 + 4) = param_2;
  *(undefined4 *)(iVar2 + 8) = param_3;
  iVar5 = iVar5 + 1;
  *(undefined4 *)(iVar2 + 0xc) = _DAT_200000b4;
  if (iVar3 <= iVar5) {
    iVar5 = 0;
  }
  *(int *)(param_1 + 0x10) = iVar6 + -1;
  *(int *)(param_1 + 0x14) = iVar5;
  if (iVar1 == 0) {
    return;
  }
  FUN_00017ea8(iVar1,1);
  return;
}


