/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017208  entry: 0x00017208
 * Size: 332 bytes   Signature: undefined FUN_00017208(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00017208(char *param_1,uint param_2,uint param_3,uint *param_4,int param_5)

{
  byte bVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  
  if ((_DAT_e000ed04 & 0x1ff) != 0) {
    return -1;
  }
  if (param_1 == (char *)0x0) {
    iVar4 = -1;
  }
  else {
    uVar5 = 0;
    bVar2 = (bool)isCurrentModePrivileged();
    if (bVar2) {
      uVar5 = isIRQinterruptsEnabled();
    }
    disableIRQinterrupts();
    if (*param_1 != '\x04') {
      bVar2 = (bool)isCurrentModePrivileged();
      if (bVar2) {
        enableIRQinterrupts((uVar5 & 1) == 1);
      }
      *(undefined4 *)(_DAT_2000006c + 0x1c) = 0xfffffffe;
      return -1;
    }
    uVar6 = uVar5;
    while (((uVar3 = *(uint *)(param_1 + 8) & param_2, param_3 == 0 || (uVar3 != param_2)) &&
           (((uint)(uVar3 != 0) & (param_3 ^ 1)) != 1))) {
      if (param_5 == 0) {
        bVar2 = (bool)isCurrentModePrivileged();
        if (bVar2) {
          enableIRQinterrupts((uVar5 & 1) == 1);
        }
        goto LAB_0001731a;
      }
      FUN_00018030(param_1,param_5,4);
      FUN_00018438();
      bVar2 = (bool)isCurrentModePrivileged();
      if (bVar2) {
        enableIRQinterrupts((uVar6 & 1) == 1);
      }
      do {
        bVar1 = *(byte *)(_DAT_2000006c + 0x14);
        if (bVar1 == 0) break;
      } while ((bVar1 & 8) == 0);
      if ((bVar1 & 8) == 8) {
        iVar4 = 0x4000;
        goto LAB_0001732e;
      }
      iVar4 = *(int *)(_DAT_2000006c + 0x1c);
      if (iVar4 != 0) {
        *(undefined4 *)(_DAT_2000006c + 0x1c) = 0;
        return iVar4;
      }
      uVar6 = 0;
      bVar2 = (bool)isCurrentModePrivileged();
      if (bVar2) {
        uVar6 = isIRQinterruptsEnabled();
      }
      disableIRQinterrupts();
      if (*param_1 != '\x04') {
        bVar2 = (bool)isCurrentModePrivileged();
        if (bVar2) {
          enableIRQinterrupts((uVar6 & 1) == 1);
        }
        *(undefined4 *)(_DAT_2000006c + 0x1c) = 0xfffffffe;
        return 0x3000;
      }
      if ((0 < param_5) && (*(int *)(_DAT_2000006c + 0x18) == 0)) {
        bVar2 = (bool)isCurrentModePrivileged();
        if (bVar2) {
          enableIRQinterrupts((uVar6 & 1) == 1);
        }
LAB_0001731a:
        *(undefined4 *)(_DAT_2000006c + 0x1c) = 0;
        return 0x2000;
      }
    }
    if (param_4 != (uint *)0x0) {
      *param_4 = uVar3;
    }
    if (param_1[0xc] != '\0') {
      *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) & ~uVar3;
    }
    bVar2 = (bool)isCurrentModePrivileged();
    if (bVar2) {
      enableIRQinterrupts((uVar6 & 1) == 1);
    }
    iVar4 = 0;
  }
LAB_0001732e:
  *(int *)(_DAT_2000006c + 0x1c) = iVar4;
  return iVar4;
}


