/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000188a0  entry: 0x000188a0
 * Size: 120 bytes   Signature: undefined FUN_000188a0(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_000188a0(int param_1)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  
  iVar2 = _DAT_2000006c;
  if ((_DAT_e000ed04 & 0x1ff) != 0) {
    return 0xffffffff;
  }
  if (param_1 < 1) {
    uVar3 = 0x2000;
  }
  else {
    uVar4 = 0;
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      uVar4 = isIRQinterruptsEnabled();
    }
    disableIRQinterrupts();
    FUN_00017d28(_DAT_2000006c);
    *(undefined1 *)(iVar2 + 0x14) = 2;
    *(int *)(iVar2 + 0x18) = param_1;
    FUN_00017db8(iVar2);
    FUN_00018438();
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((uVar4 & 1) == 1);
    }
    do {
      if (*(byte *)(iVar2 + 0x14) == 0) break;
    } while ((*(byte *)(iVar2 + 0x14) & 8) == 0);
    if (*(int *)(iVar2 + 0x18) == 0) {
      uVar3 = 0x2000;
    }
    else {
      uVar3 = *(undefined4 *)(iVar2 + 0x1c);
    }
  }
  *(undefined4 *)(iVar2 + 0x1c) = 0;
  return uVar3;
}


