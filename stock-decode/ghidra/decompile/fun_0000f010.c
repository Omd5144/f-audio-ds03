/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000f010  entry: 0x0000f010
 * Size: 206 bytes   Signature: undefined FUN_0000f010(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_0000f010(undefined4 *param_1,int param_2,undefined4 param_3)

{
  bool bVar1;
  uint uVar2;
  
  uVar2 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar2 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  *param_1 = param_3;
  if (param_2 == 1) {
    param_1[1] = 0x402e0000;
    param_1[2] = 0x402e0000;
    param_1[3] = &DAT_400d9000;
    *(undefined2 *)(param_1 + 4) = 0x71;
    _DAT_20000708 = param_1;
  }
  else if (param_2 == 2) {
    param_1[1] = 0x402e0200;
    param_1[2] = 0x402e0004;
    param_1[3] = &DAT_400da000;
    *(undefined2 *)(param_1 + 4) = 0x70;
    _DAT_2000070c = param_1;
  }
  FUN_0000ef28(param_1[3]);
  FUN_0000efa0(param_1);
  FUN_0000a118((int)*(short *)(param_1 + 4));
  FUN_0000a048((int)*(short *)(param_1 + 4));
  FUN_0000a308((int)*(short *)(param_1 + 4),1);
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    enableIRQinterrupts((uVar2 & 1) == 1);
  }
  return uVar2;
}


