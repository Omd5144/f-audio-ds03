/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00002b80  entry: 0x00002b80
 * Size: 46 bytes   Signature: undefined FUN_00002b80(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00002b80(void)

{
  DataMemoryBarrier(0x1f);
  _DAT_e000ed24 = _DAT_e000ed24 & 0xfffeffff;
  _DAT_e000ed94 = _DAT_e000ed94 & 0xfffffffe;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}


