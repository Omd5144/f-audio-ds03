/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017810  entry: 0x00017810
 * Size: 358 bytes   Signature: undefined FUN_00017810(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00017810(char *param_1,undefined4 param_2,undefined4 param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  
  if (param_1 == (char *)0x0) {
    uVar3 = 0xffffffff;
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0xffffffff;
    }
LAB_000178f4:
    *(undefined4 *)(_DAT_2000006c + 0x1c) = uVar3;
    return uVar3;
  }
  uVar9 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar9 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  if (*param_1 == '\x06') {
    iVar10 = *(int *)(param_1 + 0x10);
    if (iVar10 != 0) {
      iVar6 = *(int *)(param_1 + 0x14);
      iVar2 = *(int *)(param_1 + 4);
      iVar8 = *(int *)(param_1 + 8);
      iVar11 = *(int *)(param_1 + 0xc);
      iVar7 = iVar8 + iVar6 * 0x10;
      iVar5 = _DAT_2000006c;
      if ((_DAT_e000ed04 & 0x1ff) != 0) {
        iVar5 = 0;
      }
      if (param_4 == 0) {
        iVar5 = 0;
      }
      *(undefined4 *)(iVar7 + 4) = param_2;
      *(undefined4 *)(iVar7 + 8) = param_3;
      iVar4 = iVar6 + 1;
      *(int *)(iVar8 + iVar6 * 0x10) = iVar5;
      *(undefined4 *)(iVar7 + 0xc) = _DAT_200000b4;
      if (iVar11 <= iVar4) {
        iVar4 = 0;
      }
      *(int *)(param_1 + 0x10) = iVar10 + -1;
      *(int *)(param_1 + 0x14) = iVar4;
      if (iVar2 != 0) {
        FUN_00017ea8(iVar2,1);
      }
      if ((_DAT_e000ed04 & 0x1ff) != 0) {
        FUN_00018438();
        bVar1 = (bool)isCurrentModePrivileged();
        if (bVar1) {
          enableIRQinterrupts((uVar9 & 1) == 1);
        }
        return 0;
      }
      if (param_4 != 0) {
        iVar10 = *(int *)(param_1 + 0x1c);
        if (iVar10 != 0) {
          FUN_00018030(iVar10,param_4,4);
          FUN_00018328(iVar10);
        }
        FUN_00018438();
        bVar1 = (bool)isCurrentModePrivileged();
        if (bVar1) {
          enableIRQinterrupts((uVar9 & 1) == 1);
        }
        do {
          if (*(byte *)(_DAT_2000006c + 0x14) == 0) break;
        } while ((*(byte *)(_DAT_2000006c + 0x14) & 8) == 0);
        uVar3 = *(undefined4 *)(_DAT_2000006c + 0x1c);
        *(undefined4 *)(_DAT_2000006c + 0x1c) = 0;
        return uVar3;
      }
      FUN_00018438();
      bVar1 = (bool)isCurrentModePrivileged();
      if (bVar1) {
        enableIRQinterrupts((uVar9 & 1) == 1);
      }
      uVar3 = 0;
      goto LAB_000178f4;
    }
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((uVar9 & 1) == 1);
    }
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0xffffffff;
    }
    uVar3 = 0xfffffff4;
  }
  else {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((uVar9 & 1) == 1);
    }
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0xffffffff;
    }
    uVar3 = 0xfffffffe;
  }
  *(undefined4 *)(_DAT_2000006c + 0x1c) = uVar3;
  return 0xffffffff;
}


