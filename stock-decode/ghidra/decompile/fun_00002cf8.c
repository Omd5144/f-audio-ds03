/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00002cf8  entry: 0x00002cf8
 * Size: 52 bytes   Signature: undefined FUN_00002cf8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00002cf8(uint param_1)

{
  DataMemoryBarrier(0x1f);
  _DAT_e000ed94 = param_1 | 1;
  _DAT_e000ed24 = _DAT_e000ed24 | 0x10000;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}


