/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00005300  entry: 0x00005300
 * Size: 610 bytes   Signature: undefined FUN_00005300(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00005300(void)

{
  bool bVar1;
  uint local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  
  FUN_00002b80();
  if ((int)(_DAT_e000ed14 * 0x4000) < 0) {
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
    _DAT_e000ed14 = _DAT_e000ed14 & 0xfffdffff;
    _DAT_e000ef50 = 0;
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
  }
  if ((int)(_DAT_e000ed14 * 0x8000) < 0) {
    _DAT_e000ed84 = 0;
    DataSynchronizationBarrier(0xf);
    _DAT_e000ed14 = _DAT_e000ed14 & 0xfffeffff;
    DataSynchronizationBarrier(0xf);
    _DAT_e000ef70 = &local_18;
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
    local_18 = _DAT_e000ed80;
    local_1c = (_DAT_e000ed80 & 0xfffffff) >> 0xd;
    do {
      local_20 = (_DAT_e000ed80 & 0x1fff) >> 3;
      do {
        _DAT_e000ef74 = local_20 << 0x1e | (local_1c & 0x1ff) << 5;
        bVar1 = local_20 != 0;
        local_20 = local_20 - 1;
      } while (bVar1);
      bVar1 = local_1c != 0;
      local_1c = local_1c - 1;
    } while (bVar1);
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
  }
  _DAT_e000ed9c = 0x4000001a;
  _DAT_e000eda0 = 0x310002b;
  FUN_00002cf8(4);
  if (-1 < (int)(_DAT_e000ed14 * 0x8000)) {
    _DAT_e000ed84 = 0;
    DataSynchronizationBarrier(0xf);
    local_10 = (_DAT_e000ed80 & 0xfffffff) >> 0xd;
    do {
      local_14 = (_DAT_e000ed80 & 0x1fff) >> 3;
      do {
        _DAT_e000ef60 = local_14 << 0x1e | (local_10 & 0x1ff) << 5;
        bVar1 = local_14 != 0;
        local_14 = local_14 - 1;
      } while (bVar1);
      bVar1 = local_10 != 0;
      local_10 = local_10 - 1;
    } while (bVar1);
    DataSynchronizationBarrier(0xf);
    _DAT_e000ed14 = _DAT_e000ed14 | 0x10000;
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
  }
  if (-1 < (int)(_DAT_e000ed14 * 0x4000)) {
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
    _DAT_e000ef50 = 0;
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
    _DAT_e000ed14 = _DAT_e000ed14 | 0x20000;
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
  }
  return;
}


