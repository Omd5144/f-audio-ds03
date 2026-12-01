/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00008e00  entry: 0x00008e00
 * Size: 348 bytes   Signature: undefined FUN_00008e00(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00008e00(void)

{
  _DAT_e000ed88 = _DAT_e000ed88 | 0xf00000;
  _DAT_400b8008 = _DAT_400b8008 & 0xfffe;
  _DAT_400d0008 = _DAT_400d0008 & 0xfffe;
  if ((int)((uint)_DAT_400b8000 * 0x20000000) < 0) {
    _DAT_400b8000 = _DAT_400b8000 & 0xfffb;
  }
  if ((int)((uint)uRam400d0000 * 0x20000000) < 0) {
    uRam400d0000 = uRam400d0000 & 0xfffb;
  }
  if ((int)(_DAT_400bc000 * 0x40000) < 0) {
    _DAT_400bc004 = 0xd928c520;
  }
  else {
    _DAT_400bc004 = 0xd928;
  }
  _DAT_400bc008 = 0xffff;
  _DAT_400bc000 = _DAT_400bc000 & 0xffffff7f | 0x20;
  if ((_DAT_e000e010 & 1) != 0) {
    _DAT_e000e010 = _DAT_e000e010 & 0xfffffffe;
  }
  if (((_DAT_e000ed14 & 0x20000) != 0x20000) && (-1 < (int)(_DAT_e000ed14 * 0x4000))) {
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
    _DAT_e000ef50 = 0;
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
    _DAT_e000ed14 = _DAT_e000ed14 | 0x20000;
    DataSynchronizationBarrier(0xf);
    InstructionSynchronizationBarrier(0xf);
  }
  FUN_00002fe8();
  return;
}


