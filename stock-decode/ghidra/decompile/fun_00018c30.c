/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00018c30  entry: 0x00018c30
 * Size: 174 bytes   Signature: undefined FUN_00018c30(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00018c30(char *param_1,uint param_2)

{
  bool bVar1;
  undefined4 uVar2;
  int iVar3;
  undefined4 uVar4;
  uint uVar5;
  
  if (0xe < param_2) {
    uVar4 = 0;
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0;
    }
    uVar2 = 0xfffffff8;
LAB_00018cce:
    *(undefined4 *)(_DAT_2000006c + 0x1c) = uVar2;
    return uVar4;
  }
  uVar5 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar5 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  if (param_1 == (char *)0x0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((uVar5 & 1) == 1);
    }
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0;
    }
    uVar4 = 0xffffffff;
  }
  else if (*param_1 == '\x01') {
    if (-1 < param_1[0x14]) {
      uVar4 = 1;
      param_1[0x16] = (char)param_2;
      if (((int)param_2 < (int)(uint)(byte)param_1[0x15]) && (iVar3 = FUN_00018188(), iVar3 != 0)) {
        FUN_00018438();
      }
      bVar1 = (bool)isCurrentModePrivileged();
      if (bVar1) {
        enableIRQinterrupts((uVar5 & 1) == 1);
      }
      if ((_DAT_e000ed04 & 0x1ff) != 0) {
        return 1;
      }
      uVar2 = 0;
      goto LAB_00018cce;
    }
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((uVar5 & 1) == 1);
    }
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0;
    }
    uVar4 = 0xfffffffb;
  }
  else {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((uVar5 & 1) == 1);
    }
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0;
    }
    uVar4 = 0xfffffffe;
  }
  *(undefined4 *)(_DAT_2000006c + 0x1c) = uVar4;
  return 0;
}


