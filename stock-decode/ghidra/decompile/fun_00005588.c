/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00005588  entry: 0x00005588
 * Size: 20 bytes   Signature: undefined FUN_00005588(void)
 */

undefined4 FUN_00005588(void)

{
  bool bVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar2 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  return uVar2;
}


