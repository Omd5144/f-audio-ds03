/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00012b78  entry: 0x00012b78
 * Size: 114 bytes   Signature: undefined FUN_00012b78(void)
 */

void FUN_00012b78(int param_1,byte param_2,undefined1 param_3)

{
  if ((param_2 & 1) == 0) {
    *(uint *)(*(int *)(param_1 + 4) + 0x148) = *(uint *)(*(int *)(param_1 + 4) + 0x148) & 0xffffff7f
    ;
  }
  else {
    FUN_00012bf0(param_1 + 0x158);
    *(undefined2 *)(param_1 + 0x16a) = 0;
    *(undefined4 *)(param_1 + 0x160) = 0;
    *(undefined4 *)(param_1 + 0x164) = 0;
    *(undefined4 *)(param_1 + 0x15c) = 0;
    *(undefined1 *)(param_1 + 0x173) = param_3;
    *(uint *)(*(int *)(param_1 + 4) + 0x148) = *(uint *)(*(int *)(param_1 + 4) + 0x148) | 0x80;
  }
  return;
}


