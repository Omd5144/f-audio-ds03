/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00011090  entry: 0x00011090
 * Size: 138 bytes   Signature: undefined FUN_00011090(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00011090(char *param_1,uint param_2)

{
  bool bVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  uint uVar5;
  
  if (param_1 == (char *)0x0) {
    uVar2 = 0;
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0;
    }
    uVar3 = 0xffffffff;
  }
  else {
    uVar5 = 0;
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      uVar5 = isIRQinterruptsEnabled();
    }
    disableIRQinterrupts();
    if (*param_1 == '\x04') {
      uVar4 = *(uint *)(param_1 + 8);
      *(uint *)(param_1 + 8) = param_2 | uVar4;
      if (*(int *)(param_1 + 4) != 0 && (param_2 | uVar4) != 0) {
        FUN_00017ea8(*(int *)(param_1 + 4),1);
        FUN_00018438();
      }
      bVar1 = (bool)isCurrentModePrivileged();
      if (bVar1) {
        enableIRQinterrupts((uVar5 & 1) == 1);
      }
      uVar2 = 1;
      if ((_DAT_e000ed04 & 0x1ff) != 0) {
        return 1;
      }
      uVar3 = 0;
    }
    else {
      bVar1 = (bool)isCurrentModePrivileged();
      if (bVar1) {
        enableIRQinterrupts((uVar5 & 1) == 1);
      }
      uVar2 = 0;
      if ((_DAT_e000ed04 & 0x1ff) != 0) {
        return 0;
      }
      uVar3 = 0xfffffffe;
    }
  }
  *(undefined4 *)(_DAT_2000006c + 0x1c) = uVar3;
  return uVar2;
}


