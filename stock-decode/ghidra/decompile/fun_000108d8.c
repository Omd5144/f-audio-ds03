/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000108d8  entry: 0x000108d8
 * Size: 96 bytes   Signature: undefined FUN_000108d8(void)
 */

void FUN_000108d8(int param_1,undefined4 *param_2)

{
  byte bVar1;
  int iVar2;
  byte bVar3;
  int iVar4;
  undefined4 uVar5;
  int iVar6;
  undefined4 uVar7;
  
  iVar6 = *(int *)(param_1 + 8);
  iVar4 = *(int *)(param_1 + 0x18);
  iVar2 = iVar6 + iVar4 * 0x10;
  uVar7 = *(undefined4 *)(iVar2 + 4);
  uVar5 = *(undefined4 *)(iVar2 + 8);
  param_2[3] = *(undefined4 *)(iVar2 + 0xc);
  param_2[1] = uVar7;
  param_2[2] = uVar5;
  *param_2 = *(undefined4 *)(iVar6 + iVar4 * 0x10);
  iVar4 = *(int *)(param_1 + 0x18) + 1;
  iVar2 = *(int *)(param_1 + 0x1c);
  if (*(int *)(param_1 + 0xc) <= iVar4) {
    iVar4 = 0;
  }
  *(int *)(param_1 + 0x18) = iVar4;
  *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
  if (iVar2 == 0) {
    return;
  }
  bVar3 = 0x11;
  if ((*(int *)(iVar2 + 4) != 0) && (bVar1 = *(byte *)(*(int *)(iVar2 + 4) + 0x15), bVar1 < 0x11)) {
    bVar3 = bVar1;
  }
  if (bVar3 < *(byte *)(iVar2 + 0x16)) {
    FUN_00018c30();
    return;
  }
  FUN_00018170();
  return;
}


