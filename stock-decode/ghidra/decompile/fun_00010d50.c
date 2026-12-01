/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00010d50  entry: 0x00010d50
 * Size: 114 bytes   Signature: undefined FUN_00010d50(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00010d50(void)

{
  bool bVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  
  uVar4 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar4 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  _DAT_2000005c = 0;
  DAT_20000060 = 1;
  iVar3 = 0x10;
  DAT_20000061 = 0;
  _DAT_20000064 = 0;
  _DAT_20000068 = 0;
  _DAT_2000006c = 0;
  _DAT_20000070 = 0;
  puVar2 = (undefined4 *)&DAT_20000070;
  do {
    iVar3 = iVar3 + -1;
    puVar2 = puVar2 + 1;
    *puVar2 = 0;
  } while (iVar3 != 0);
  FUN_0000ed50();
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    enableIRQinterrupts((uVar4 & 1) == 1);
  }
  return;
}


