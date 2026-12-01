/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017ea8  entry: 0x00017ea8
 * Size: 276 bytes   Signature: undefined FUN_00017ea8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00017ea8(int param_1,int param_2)

{
  char *pcVar1;
  int iVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  if ((_DAT_20000064 != 0) && (0 < *(int *)(param_1 + 0x18))) {
    iVar6 = _DAT_20000064;
    if (_DAT_20000064 == param_1) {
      _DAT_20000064 = *(int *)(param_1 + 0x20);
    }
    else {
      do {
        iVar2 = iVar6;
        iVar6 = *(int *)(iVar2 + 0x20);
        if (iVar6 == 0) goto LAB_00017eda;
        if (iVar6 == param_1) {
          if (*(int *)(param_1 + 0x20) != iVar6) {
            *(int *)(iVar2 + 0x20) = *(int *)(param_1 + 0x20);
            goto LAB_00017ef2;
          }
          uVar4 = *(undefined4 *)(iVar6 + 0x2c);
          pcVar1 = s_thread__s_why_same___00017fe8;
          goto LAB_00017ede;
        }
      } while (iVar6 != iVar2);
      FUN_00018e44(s_thread_timeout_list_why_repeat___00017fc0,*(undefined4 *)(iVar2 + 0x2c));
LAB_00017eda:
      uVar4 = *(undefined4 *)(param_1 + 0x2c);
      pcVar1 = (char *)0x18000;
LAB_00017ede:
      FUN_00018e44(pcVar1,uVar4);
    }
  }
LAB_00017ef2:
  *(undefined4 *)(param_1 + 0x20) = 0;
  if (param_2 == 0) {
    return;
  }
  iVar6 = *(int *)(param_1 + 0x10);
  if (iVar6 != 0) {
    iVar2 = *(int *)(iVar6 + 4);
    *(undefined4 *)(param_1 + 0x10) = 0;
    if (iVar2 == param_1) {
      *(undefined4 *)(iVar6 + 4) = *(undefined4 *)(param_1 + 0x24);
    }
    else {
      do {
        iVar6 = *(int *)(iVar2 + 0x24);
        if (iVar6 == 0) {
          iVar5 = 1;
        }
        else if (iVar6 == param_1) {
          *(undefined4 *)(iVar2 + 0x24) = *(undefined4 *)(param_1 + 0x24);
          iVar5 = 3;
        }
        else {
          iVar5 = 0;
          iVar2 = iVar6;
        }
      } while (iVar5 == 0);
      if (iVar5 == 3) {
        iVar5 = 0;
      }
      if (iVar5 != 0) goto LAB_00017f3c;
    }
    *(undefined4 *)(param_1 + 0x24) = 0;
  }
LAB_00017f3c:
  uVar3 = (uint)*(byte *)(param_1 + 0x15);
  iVar6 = *(int *)(&DAT_20000074 + uVar3 * 4);
  if (iVar6 == 0) {
    *(int *)(param_1 + 0x20) = param_1;
    iVar6 = _DAT_2000006c;
    *(int *)(param_1 + 0x24) = param_1;
    *(int *)(&DAT_20000074 + uVar3 * 4) = param_1;
    _DAT_2000005c = _DAT_2000005c | 1 << uVar3;
    if (uVar3 <= *(byte *)(iVar6 + 0x15)) {
      DAT_20000061 = 1;
    }
  }
  else if (iVar6 == param_1) {
    FUN_00018e44(s_thread___s__already_in_readylist_0001beda,*(undefined4 *)(param_1 + 0x2c));
  }
  else {
    *(int *)(param_1 + 0x24) = iVar6;
    *(undefined4 *)(param_1 + 0x20) = *(undefined4 *)(*(int *)(&DAT_20000074 + uVar3 * 4) + 0x20);
    *(int *)(*(int *)(*(int *)(&DAT_20000074 + uVar3 * 4) + 0x20) + 0x24) = param_1;
    *(int *)(*(int *)(&DAT_20000074 + uVar3 * 4) + 0x20) = param_1;
  }
  *(undefined1 *)(param_1 + 0x14) = 0;
  return;
}


