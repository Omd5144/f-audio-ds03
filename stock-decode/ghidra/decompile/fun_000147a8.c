/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000147a8  entry: 0x000147a8
 * Size: 236 bytes   Signature: undefined FUN_000147a8(void)
 */

uint FUN_000147a8(int param_1)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  int local_24;
  int local_20;
  
  uVar2 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar2 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  FUN_0000a118((int)*(short *)(param_1 + 0x10));
  FUN_00018e44(s_usb_do_close_0001c3d3);
  iVar3 = *(int *)(param_1 + 4);
  *(undefined4 *)(iVar3 + 0x148) = 0;
  *(uint *)(iVar3 + 0x140) = *(uint *)(iVar3 + 0x140) & 0xfffffffe;
  *(uint *)(iVar3 + 0x140) = *(uint *)(iVar3 + 0x140) | 2;
  for (local_20 = 0; local_20 < 100000; local_20 = local_20 + 1) {
  }
  *(undefined4 *)(iVar3 + 0x144) = 0xffffffff;
  for (local_24 = 0; local_24 < 100000; local_24 = local_24 + 1) {
  }
  FUN_00003ed8();
  if (*(undefined1 **)(param_1 + 0xc) == &DAT_400d9000) {
    FUN_00002e10();
  }
  else if (*(undefined1 **)(param_1 + 0xc) == &DAT_400da000) {
    FUN_00003eb0();
  }
  FUN_0000a048((int)*(short *)(param_1 + 0x10));
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    enableIRQinterrupts((uVar2 & 1) == 1);
  }
  return uVar2;
}


