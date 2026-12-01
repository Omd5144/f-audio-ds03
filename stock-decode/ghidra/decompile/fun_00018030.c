/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00018030  entry: 0x00018030
 * Size: 318 bytes   Signature: undefined FUN_00018030(void)
 */

/* WARNING: Removing unreachable block (ram,0x0001813e) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00018030(int param_1,int param_2,undefined1 param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  iVar1 = _DAT_2000006c;
  uVar6 = (uint)*(byte *)(_DAT_2000006c + 0x15);
  DAT_20000061 = 1;
  iVar2 = *(int *)(&DAT_20000074 + uVar6 * 4);
  if (iVar2 == 0) {
    _DAT_2000005c = _DAT_2000005c & ~(1 << uVar6);
    FUN_00018e44(s_prio__d_is_null_list_0001bf2d,uVar6);
  }
  else {
    if (iVar2 == _DAT_2000006c) {
      *(undefined4 *)(&DAT_20000074 + uVar6 * 4) = *(undefined4 *)(iVar2 + 0x20);
    }
    if (*(int *)(&DAT_20000074 + uVar6 * 4) == iVar1) {
      *(undefined4 *)(&DAT_20000074 + uVar6 * 4) = 0;
      _DAT_2000005c = _DAT_2000005c & ~(1 << uVar6);
    }
    else {
      iVar5 = *(int *)(iVar1 + 0x20);
      iVar2 = *(int *)(iVar1 + 0x24);
      *(int *)(iVar2 + 0x20) = iVar5;
      *(int *)(iVar5 + 0x24) = iVar2;
    }
  }
  iVar2 = _DAT_2000006c;
  *(undefined4 *)(iVar1 + 0x20) = 0;
  *(undefined4 *)(iVar1 + 0x24) = 0;
  *(undefined4 *)(iVar2 + 0x20) = 0;
  if (param_2 < 1) {
    *(undefined4 *)(iVar2 + 0x18) = 0;
    iVar5 = _DAT_20000064;
    iVar1 = _DAT_2000006c;
  }
  else {
    *(int *)(iVar2 + 0x18) = param_2;
    iVar4 = _DAT_20000064;
    iVar5 = iVar2;
    iVar1 = _DAT_2000006c;
    if (_DAT_20000064 != 0) {
      do {
        iVar3 = iVar4;
        iVar4 = *(int *)(iVar3 + 0x20);
        if (iVar4 == 0) goto LAB_000180f8;
        if (iVar3 == iVar2) {
          FUN_00018e44(s_thread__s_already_in_tiimeout_li_0001bf44,*(undefined4 *)(iVar3 + 0x2c));
          iVar5 = _DAT_20000064;
          iVar1 = _DAT_2000006c;
          goto joined_r0x00018104;
        }
      } while (iVar3 != iVar4);
      FUN_00018e44(s_insert_thread_to_timeout_list___c_0001bf02,*(undefined4 *)(iVar3 + 0x2c));
LAB_000180f8:
      iVar5 = _DAT_20000064;
      iVar1 = _DAT_2000006c;
      if (iVar3 != iVar2) {
        *(int *)(iVar3 + 0x20) = iVar2;
        iVar5 = _DAT_20000064;
        iVar1 = _DAT_2000006c;
      }
    }
  }
joined_r0x00018104:
  _DAT_20000064 = iVar5;
  _DAT_2000006c = iVar1;
  if (param_1 != 0) {
    iVar2 = *(int *)(param_1 + 4);
    *(int *)(iVar1 + 0x10) = param_1;
    if (iVar2 == 0) {
      *(int *)(param_1 + 4) = iVar1;
      *(undefined4 *)(iVar1 + 0x24) = 0;
    }
    else if (*(byte *)(iVar2 + 0x15) < *(byte *)(iVar1 + 0x15)) {
      while (iVar5 = *(int *)(iVar2 + 0x24), iVar5 != 0) {
        if (*(byte *)(iVar1 + 0x15) <= *(byte *)(iVar5 + 0x15)) {
          *(int *)(iVar2 + 0x24) = iVar1;
          *(int *)(iVar1 + 0x24) = iVar5;
          goto LAB_00018160;
        }
        iVar2 = iVar5;
      }
      *(int *)(iVar2 + 0x24) = iVar1;
    }
    else {
      *(int *)(iVar1 + 0x24) = iVar2;
      *(int *)(param_1 + 4) = iVar1;
    }
  }
LAB_00018160:
  *(undefined1 *)(_DAT_2000006c + 0x14) = param_3;
  return;
}


