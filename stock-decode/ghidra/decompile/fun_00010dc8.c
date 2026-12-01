/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00010dc8  entry: 0x00010dc8
 * Size: 162 bytes   Signature: undefined FUN_00010dc8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00010dc8(void)

{
  bool bVar1;
  char cVar2;
  
  disableIRQinterrupts();
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setProcessStackPointer(0);
  }
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setThreadModePrivileged(1);
    bVar1 = (bool)isThreadMode();
    if (bVar1) {
      cVar2 = isUsingMainStack();
      setStackMode(cVar2 == '\x01');
    }
  }
  InstructionSynchronizationBarrier(0xf);
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    setMainStackPointer(*_DAT_e000ed08);
  }
  DataMemoryBarrier(0x1f);
  InstructionSynchronizationBarrier(0xf);
  enableIRQinterrupts();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}


