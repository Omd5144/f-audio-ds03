/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017db8  entry: 0x00017db8
 * Size: 74 bytes   Signature: undefined FUN_00017db8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00017db8(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar2 = _DAT_20000064;
  if (_DAT_20000064 == 0) {
    _DAT_20000064 = param_1;
    return;
  }
  do {
    iVar1 = iVar2;
    iVar2 = *(int *)(iVar1 + 0x20);
    if (iVar2 == 0) goto LAB_00017de4;
    if (iVar1 == param_1) {
      FUN_00018e44(s_thread__s_already_in_tiimeout_li_0001bf44,*(undefined4 *)(iVar1 + 0x2c));
      return;
    }
  } while (iVar1 != iVar2);
  FUN_00018e44(s_insert_thread_to_timeout_list___c_0001bf02,*(undefined4 *)(iVar1 + 0x2c));
LAB_00017de4:
  if (iVar1 == param_1) {
    return;
  }
  *(int *)(iVar1 + 0x20) = param_1;
  return;
}


