/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000d608  entry: 0x0000d608
 * Size: 182 bytes   Signature: undefined FUN_0000d608(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_0000d608(void)

{
  bool bVar1;
  uint uVar2;
  
  uVar2 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar2 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  if (_DAT_401b0030 == 0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((uVar2 & 1) == 1);
    }
  }
  else {
    _DAT_401b0030 = 0;
    FUN_00018e44(s_audio_DMA_Stop_0001c534);
    DAT_400e801a = 0;
    _DAT_400e901c = 0;
    _DAT_400e9038 = 0;
    _DAT_400e9018 = 0;
    DAT_400e801f = 1;
    DAT_400e801c = 1;
    DAT_400e8018 = 0x40;
    _DAT_400e903c = _DAT_400e901c;
    FUN_0000a150();
    FUN_0000a078(1);
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((uVar2 & 1) == 1);
    }
  }
  return uVar2;
}


