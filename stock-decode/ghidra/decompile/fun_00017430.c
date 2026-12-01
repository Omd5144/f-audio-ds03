/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017430  entry: 0x00017430
 * Size: 158 bytes   Signature: undefined FUN_00017430(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00017430(char *param_1)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  uint uVar5;
  
  if (param_1 == (char *)0x0) {
    uVar3 = 0;
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0;
    }
    uVar4 = 0xffffffff;
  }
  else {
    uVar5 = 0;
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      uVar5 = isIRQinterruptsEnabled();
    }
    disableIRQinterrupts();
    if (*param_1 == '\x03') {
      iVar2 = *(int *)(param_1 + 4);
      if (param_1[8] == '\0') {
        param_1[9] = '\x01';
        if (iVar2 != 0) {
          do {
            FUN_00017ea8(iVar2,1);
            iVar2 = *(int *)(param_1 + 4);
          } while (iVar2 != 0);
          FUN_00018438();
        }
      }
      else if (iVar2 == 0) {
        param_1[9] = '\x01';
      }
      else {
        FUN_00017ea8(iVar2,1);
        FUN_00018438();
      }
      bVar1 = (bool)isCurrentModePrivileged();
      if (bVar1) {
        enableIRQinterrupts((uVar5 & 1) == 1);
      }
      uVar3 = 1;
      if ((_DAT_e000ed04 & 0x1ff) != 0) {
        return 1;
      }
      uVar4 = 0;
    }
    else {
      bVar1 = (bool)isCurrentModePrivileged();
      if (bVar1) {
        enableIRQinterrupts((uVar5 & 1) == 1);
      }
      uVar3 = 0;
      if ((_DAT_e000ed04 & 0x1ff) != 0) {
        return 0;
      }
      uVar4 = 0xfffffffe;
    }
  }
  *(undefined4 *)(_DAT_2000006c + 0x1c) = uVar4;
  return uVar3;
}


