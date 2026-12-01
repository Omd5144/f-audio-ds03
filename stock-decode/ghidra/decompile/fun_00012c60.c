/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00012c60  entry: 0x00012c60
 * Size: 168 bytes   Signature: undefined FUN_00012c60(void)
 */

void FUN_00012c60(int param_1)

{
  ushort uVar1;
  int iVar2;
  undefined4 uVar3;
  uint local_18;
  
  iVar2 = FUN_00012bf0(param_1 + 0x158);
  *(int *)(param_1 + 0x160) = *(int *)(param_1 + 0x160) + iVar2;
  uVar1 = *(short *)(param_1 + 0x16a) + 1;
  *(ushort *)(param_1 + 0x16a) = uVar1;
  if (7999 < uVar1) {
    local_18 = *(uint *)(param_1 + 0x160) >> (uint)*(byte *)(param_1 + 0x173);
    if (*(int *)(*(int *)(param_1 + 0xe4) + 0x38) != 0) {
      iVar2 = (**(code **)(*(int *)(param_1 + 0xe4) + 0x38))(*(undefined4 *)(param_1 + 0x134));
      local_18 = local_18 + iVar2;
    }
    if (*(int *)(param_1 + 0x164) != 0) {
      uVar3 = FUN_00002da0(local_18);
      **(undefined4 **)(param_1 + 0xf0) = uVar3;
    }
    *(uint *)(param_1 + 0x164) = local_18;
    *(undefined4 *)(param_1 + 0x15c) = 0;
    *(undefined2 *)(param_1 + 0x16a) = 0;
    *(undefined4 *)(param_1 + 0x160) = 0;
  }
  return;
}


