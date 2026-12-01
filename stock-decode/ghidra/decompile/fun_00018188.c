/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00018188  entry: 0x00018188
 * Size: 406 bytes   Signature: undefined FUN_00018188(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00018188(int param_1,byte param_2)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  if (*(byte *)(param_1 + 0x14) == 0) {
    uVar6 = (uint)*(byte *)(param_1 + 0x15);
    if (_DAT_2000006c == param_1) {
      DAT_20000061 = 1;
    }
    iVar4 = *(int *)(&DAT_20000074 + uVar6 * 4);
    if (iVar4 == 0) {
      _DAT_2000005c = _DAT_2000005c & ~(1 << uVar6);
      FUN_00018e44(s_prio__d_is_null_list_0001bf2d);
    }
    else {
      if (iVar4 == param_1) {
        *(undefined4 *)(&DAT_20000074 + uVar6 * 4) = *(undefined4 *)(iVar4 + 0x20);
      }
      if (*(int *)(&DAT_20000074 + uVar6 * 4) == param_1) {
        *(undefined4 *)(&DAT_20000074 + uVar6 * 4) = 0;
        _DAT_2000005c = _DAT_2000005c & ~(1 << uVar6);
      }
      else {
        iVar3 = *(int *)(param_1 + 0x20);
        iVar4 = *(int *)(param_1 + 0x24);
        *(int *)(iVar4 + 0x20) = iVar3;
        *(int *)(iVar3 + 0x24) = iVar4;
      }
    }
    uVar6 = (uint)param_2;
    *(undefined4 *)(param_1 + 0x20) = 0;
    *(undefined4 *)(param_1 + 0x24) = 0;
    iVar4 = *(int *)(&DAT_20000074 + uVar6 * 4);
    *(byte *)(param_1 + 0x15) = param_2;
    if (iVar4 == 0) {
      bVar1 = *(byte *)(_DAT_2000006c + 0x15);
      *(int *)(param_1 + 0x20) = param_1;
      *(int *)(param_1 + 0x24) = param_1;
      *(int *)(&DAT_20000074 + uVar6 * 4) = param_1;
      _DAT_2000005c = _DAT_2000005c | 1 << uVar6;
      if (uVar6 <= bVar1) {
        DAT_20000061 = 1;
      }
    }
    else if (iVar4 == param_1) {
      FUN_00018e44(s_thread___s__already_in_readylist_0001beda,*(undefined4 *)(param_1 + 0x2c));
    }
    else {
      *(int *)(param_1 + 0x24) = iVar4;
      *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(*(int *)(&DAT_20000074 + uVar6 * 4) + 0x20);
      *(int *)(*(int *)(*(int *)(&DAT_20000074 + uVar6 * 4) + 0x20) + 0x24) = param_1;
      *(int *)(*(int *)(&DAT_20000074 + uVar6 * 4) + 0x20) = param_1;
    }
    *(undefined1 *)(param_1 + 0x14) = 0;
    return 1;
  }
  if ((*(byte *)(param_1 + 0x14) & 5) != 4) {
    *(byte *)(param_1 + 0x15) = param_2;
    return 0;
  }
  iVar4 = *(int *)(param_1 + 0x10);
  if (iVar4 != 0) {
    iVar3 = *(int *)(iVar4 + 4);
    if (iVar3 == param_1) {
      *(undefined4 *)(iVar4 + 4) = *(undefined4 *)(param_1 + 0x24);
    }
    else {
      do {
        iVar4 = *(int *)(iVar3 + 0x24);
        if (iVar4 == 0) {
          iVar5 = 1;
        }
        else if (iVar4 == param_1) {
          *(undefined4 *)(iVar3 + 0x24) = *(undefined4 *)(param_1 + 0x24);
          iVar5 = 3;
        }
        else {
          iVar5 = 0;
          iVar3 = iVar4;
        }
      } while (iVar5 == 0);
      if (iVar5 == 3) {
        iVar5 = 0;
      }
      if (iVar5 != 0) goto LAB_00018248;
    }
    *(undefined4 *)(param_1 + 0x24) = 0;
  }
LAB_00018248:
  iVar4 = *(int *)(param_1 + 0x10);
  *(byte *)(param_1 + 0x15) = param_2;
  if (iVar4 != 0) {
    iVar3 = *(int *)(iVar4 + 4);
    if (iVar3 == 0) {
      *(int *)(iVar4 + 4) = param_1;
      *(undefined4 *)(param_1 + 0x24) = 0;
      return 0;
    }
    if (*(byte *)(iVar3 + 0x15) < param_2) {
      do {
        iVar4 = *(int *)(iVar3 + 0x24);
        if (iVar4 == 0) {
          *(int *)(iVar3 + 0x24) = param_1;
LAB_0001826a:
          bVar2 = false;
        }
        else {
          if (param_2 <= *(byte *)(iVar4 + 0x15)) {
            *(int *)(iVar3 + 0x24) = param_1;
            *(int *)(param_1 + 0x24) = iVar4;
            goto LAB_0001826a;
          }
          bVar2 = true;
          iVar3 = iVar4;
        }
      } while (bVar2);
    }
    else {
      *(int *)(param_1 + 0x24) = iVar3;
      *(int *)(iVar4 + 4) = param_1;
    }
  }
  return 0;
}


