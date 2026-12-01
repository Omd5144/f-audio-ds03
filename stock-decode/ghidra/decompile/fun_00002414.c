/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: Reset_Handler  entry: 0x00002414
 * Size: 32 bytes   Signature: undefined Reset_Handler(void)
 */

void Reset_Handler(void)

{
  bool bVar1;
  undefined4 *puVar2;
  undefined4 uVar3;
  
  puVar2 = DAT_00002430;
  disableIRQinterrupts();
  *DAT_0000242c = DAT_00002430;
  uVar3 = *puVar2;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setMainStackPointer(uVar3);
  }
  (*DAT_00002434)(DAT_00002434,puVar2,uVar3);
  enableIRQinterrupts();
                    /* WARNING: Could not recover jumptable at 0x0000242a. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_00002438)();
  return;
}


