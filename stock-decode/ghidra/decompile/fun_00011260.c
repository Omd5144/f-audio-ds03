/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00011260  entry: 0x00011260
 * Size: 266 bytes   Signature: undefined FUN_00011260(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00011260(void)

{
  bool bVar1;
  short local_1a;
  uint local_14;
  uint local_10;
  uint local_c;
  
  for (local_1a = -1; local_1a < 0x98; local_1a = local_1a + 1) {
    FUN_0000a0a8((int)local_1a);
    FUN_00009fe8((int)local_1a);
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  _DAT_e000ef50 = 0;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  _DAT_e000ed84 = 0;
  DataSynchronizationBarrier(0xf);
  _DAT_e000ed14 = _DAT_e000ed14 & 0xfffcffff;
  DataSynchronizationBarrier(0xf);
  _DAT_e000ef70 = &local_c;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  local_c = _DAT_e000ed80;
  local_10 = (_DAT_e000ed80 & 0xfffffff) >> 0xd;
  do {
    local_14 = (_DAT_e000ed80 & 0x1fff) >> 3;
    do {
      _DAT_e000ef74 = local_14 << 0x1e | (local_10 & 0x1ff) << 5;
      bVar1 = local_14 != 0;
      local_14 = local_14 - 1;
    } while (bVar1);
    bVar1 = local_10 != 0;
    local_10 = local_10 - 1;
  } while (bVar1);
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  FUN_0000a3e0();
  return;
}


