/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017d28  entry: 0x00017d28
 * Size: 142 bytes   Signature: undefined FUN_00017d28(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00017d28(int param_1)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = (uint)*(byte *)(param_1 + 0x15);
  if (_DAT_2000006c == param_1) {
    DAT_20000061 = 1;
  }
  iVar3 = *(int *)(&DAT_20000074 + uVar1 * 4);
  if (iVar3 == 0) {
    _DAT_2000005c = _DAT_2000005c & ~(1 << uVar1);
    FUN_00018e44(s_prio__d_is_null_list_0001bf2d);
  }
  else {
    if (iVar3 == param_1) {
      *(undefined4 *)(&DAT_20000074 + uVar1 * 4) = *(undefined4 *)(iVar3 + 0x20);
    }
    if (*(int *)(&DAT_20000074 + uVar1 * 4) == param_1) {
      *(undefined4 *)(&DAT_20000074 + uVar1 * 4) = 0;
      _DAT_2000005c = _DAT_2000005c & ~(1 << uVar1);
    }
    else {
      iVar2 = *(int *)(param_1 + 0x20);
      iVar3 = *(int *)(param_1 + 0x24);
      *(int *)(iVar3 + 0x20) = iVar2;
      *(int *)(iVar2 + 0x24) = iVar3;
    }
  }
  *(undefined4 *)(param_1 + 0x20) = 0;
  *(undefined4 *)(param_1 + 0x24) = 0;
  return;
}


