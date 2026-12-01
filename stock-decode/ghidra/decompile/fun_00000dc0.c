/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00000dc0  entry: 0x00000dc0
 * Size: 42 bytes   Signature: undefined FUN_00000dc0(void)
 */

void FUN_00000dc0(void)

{
  undefined1 *puVar1;
  undefined4 *puVar2;
  
  puVar1 = DAT_00000dec;
  *DAT_00000dec = 0;
  *puVar1 = 1;
  puVar1[5] = 0;
  puVar1[5] = 1;
  puVar1[4] = 0;
  puVar1[4] = 1;
  puVar1[2] = 0;
  puVar1[2] = 1;
  puVar2 = DAT_00000df0;
  *DAT_00000df0 = 0xffffffff;
  puVar2[1] = 0xffffffff;
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}


