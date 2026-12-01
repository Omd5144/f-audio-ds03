/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00011060  entry: 0x00011060
 * Size: 46 bytes   Signature: undefined FUN_00011060(void)
 */

uint FUN_00011060(undefined1 param_1)

{
  bool bVar1;
  uint uVar2;
  
  uVar2 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar2 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  DAT_200002d4 = param_1;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    enableIRQinterrupts((uVar2 & 1) == 1);
  }
  return uVar2;
}


