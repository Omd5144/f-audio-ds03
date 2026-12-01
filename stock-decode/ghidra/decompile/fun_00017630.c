/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017630  entry: 0x00017630
 * Size: 360 bytes   Signature: undefined FUN_00017630(void)
 */

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00017630(char *param_1,undefined4 *param_2,int param_3)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  byte bVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  undefined4 uVar9;
  uint uVar10;
  
  if ((_DAT_e000ed04 & 0x1ff) != 0) {
    return -1;
  }
  if ((param_1 == (char *)0x0) || (param_2 == (undefined4 *)0x0)) {
    iVar8 = -1;
  }
  else {
    uVar10 = 0;
    bVar2 = (bool)isCurrentModePrivileged();
    if (bVar2) {
      uVar10 = isIRQinterruptsEnabled();
    }
    disableIRQinterrupts();
    if (*param_1 != '\x06') {
      bVar2 = (bool)isCurrentModePrivileged();
      if (bVar2) {
        enableIRQinterrupts((uVar10 & 1) == 1);
      }
      *(undefined4 *)(_DAT_2000006c + 0x1c) = 0xfffffffe;
      return -1;
    }
    if (*(int *)(param_1 + 0x10) < *(int *)(param_1 + 0xc)) {
      iVar3 = *(int *)(param_1 + 8);
      iVar8 = 0;
      iVar5 = *(int *)(param_1 + 0x18);
      iVar6 = iVar3 + iVar5 * 0x10;
      uVar7 = *(undefined4 *)(iVar6 + 4);
      uVar9 = *(undefined4 *)(iVar6 + 8);
      param_2[3] = *(undefined4 *)(iVar6 + 0xc);
      param_2[1] = uVar7;
      param_2[2] = uVar9;
      *param_2 = *(undefined4 *)(iVar3 + iVar5 * 0x10);
      iVar5 = *(int *)(param_1 + 0x18) + 1;
      iVar3 = *(int *)(param_1 + 0x1c);
      if (*(int *)(param_1 + 0xc) <= iVar5) {
        iVar5 = 0;
      }
      *(int *)(param_1 + 0x18) = iVar5;
      *(int *)(param_1 + 0x10) = *(int *)(param_1 + 0x10) + 1;
      if (iVar3 != 0) {
        bVar4 = 0x11;
        if ((*(int *)(iVar3 + 4) != 0) &&
           (bVar1 = *(byte *)(*(int *)(iVar3 + 4) + 0x15), bVar1 < 0x11)) {
          bVar4 = bVar1;
        }
        if (bVar4 < *(byte *)(iVar3 + 0x16)) {
          FUN_00018c30();
        }
        else {
          FUN_00018170();
        }
      }
      bVar2 = (bool)isCurrentModePrivileged();
      if (bVar2) {
        enableIRQinterrupts((uVar10 & 1) == 1);
      }
    }
    else {
      if (param_3 == 0) {
        bVar2 = (bool)isCurrentModePrivileged();
        if (bVar2) {
          enableIRQinterrupts((uVar10 & 1) == 1);
        }
LAB_00017752:
        *(undefined4 *)(_DAT_2000006c + 0x1c) = 0;
        return 0x2000;
      }
      FUN_00018030(param_1,param_3,4);
      FUN_00018438();
      bVar2 = (bool)isCurrentModePrivileged();
      if (bVar2) {
        enableIRQinterrupts((uVar10 & 1) == 1);
      }
      bVar4 = *(byte *)(_DAT_2000006c + 0x14);
      while ((bVar4 != 0 && ((bVar4 & 8) == 0))) {
        bVar4 = *(byte *)(_DAT_2000006c + 0x14);
      }
      if ((bVar4 & 8) == 8) {
        iVar8 = 0x4000;
      }
      else {
        iVar8 = *(int *)(_DAT_2000006c + 0x1c);
        if (iVar8 != 0) {
          *(undefined4 *)(_DAT_2000006c + 0x1c) = 0;
          return iVar8;
        }
        if ((0 < param_3) && (*(int *)(_DAT_2000006c + 0x18) == 0)) goto LAB_00017752;
        FUN_000108d8(param_1,param_2);
        iVar8 = 0;
      }
    }
  }
  *(int *)(_DAT_2000006c + 0x1c) = iVar8;
  return iVar8;
}


