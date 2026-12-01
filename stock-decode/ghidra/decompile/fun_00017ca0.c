/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017ca0  entry: 0x00017ca0
 * Size: 132 bytes   Signature: undefined FUN_00017ca0(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00017ca0(int param_1)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = (uint)*(byte *)(param_1 + 0x15);
  iVar2 = *(int *)(&DAT_20000074 + uVar1 * 4);
  if (iVar2 == 0) {
    *(int *)(param_1 + 0x20) = param_1;
    *(int *)(param_1 + 0x24) = param_1;
    *(int *)(&DAT_20000074 + uVar1 * 4) = param_1;
    _DAT_2000005c = _DAT_2000005c | 1 << uVar1;
    if (uVar1 <= *(byte *)(_DAT_2000006c + 0x15)) {
      DAT_20000061 = 1;
    }
  }
  else if (iVar2 == param_1) {
    FUN_00018e44(s_thread___s__already_in_readylist_0001beda,*(undefined4 *)(param_1 + 0x2c));
  }
  else {
    *(int *)(param_1 + 0x24) = iVar2;
    *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(*(int *)(&DAT_20000074 + uVar1 * 4) + 0x20);
    *(int *)(*(int *)(*(int *)(&DAT_20000074 + uVar1 * 4) + 0x20) + 0x24) = param_1;
    *(int *)(*(int *)(&DAT_20000074 + uVar1 * 4) + 0x20) = param_1;
  }
  *(undefined1 *)(param_1 + 0x14) = 0;
  return;
}


