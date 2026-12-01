/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000d290  entry: 0x0000d290
 * Size: 886 bytes   Signature: undefined FUN_0000d290(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_0000d290(int param_1,uint param_2,uint param_3,int param_4)

{
  bool bVar1;
  uint uVar2;
  undefined1 local_2d;
  
  if (((param_2 & 3) == 0) && ((param_3 & 3) == 0)) {
    FUN_00018e44(s_audio_dma_start____d_0x_x_0x_x_0_0001c545,param_1,param_2,param_3,param_4);
    uVar2 = 0;
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      uVar2 = isIRQinterruptsEnabled();
    }
    disableIRQinterrupts();
    _DAT_401b0008 = _DAT_401b0008 & 0xfffffffe;
    _DAT_400ec004 = _DAT_400ec004 & 0xffffff81 | 0x80000001;
    if (param_4 != 0) {
      FUN_0000a078();
      FUN_0000a248(1);
      FUN_0000a398(1,0);
    }
    _DAT_200002f0 = 0;
    _DAT_200002ec = 0xda01;
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((uVar2 & 1) == 1);
    }
    if (0x2b10ff < param_1) {
      _DAT_400ec000 = _DAT_400ec000 & 0xffffffc1 | 0x80000041;
      _DAT_400e9020 = param_2 + 4;
      _DAT_400e9024 = 8;
      _DAT_400e903e = (undefined2)(param_3 >> 3);
      uRam400e9010 = 0x401b0288;
      uRam400e9006 = 0x202;
      uRam400e9008 = 4;
      uRam400e9004 = 8;
      uRam400e9014 = 0;
      iRam400e900c = -param_3;
      _DAT_400e9018 = 0;
      uRam400e9016 = (undefined2)(param_3 >> 3);
      _DAT_400e901c = 0;
      _DAT_401b0030 = 5;
      uRam400e9000 = param_2;
      uRam400e901e = uRam400e9016;
    }
    else {
      _DAT_400e9024 = 4;
      _DAT_400e903e = (undefined2)(param_3 >> 2);
      _DAT_401b0030 = 1;
      _DAT_400e9020 = param_2;
    }
    _DAT_400e903c = 6;
    _DAT_400e9038 = 0;
    _DAT_400e9034 = 0;
    _DAT_400e9030 = &DAT_401b0280;
    _DAT_400e902c = -param_3;
    _DAT_400e9028 = 4;
    _DAT_400e9026 = 0x202;
    DAT_400e801b = 0x2b10ff >= param_1;
    _DAT_401b0008 = _DAT_401b0008 | 1;
    local_2d = 1;
    _DAT_200002e8 = param_4;
    _DAT_400e9036 = _DAT_400e903e;
  }
  else {
    local_2d = 0;
  }
  return local_2d;
}


