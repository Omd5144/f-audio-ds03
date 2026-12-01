/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00000814  entry: 0x00000814
 * Size: 42 bytes   Signature: undefined FUN_00000814(void)
 */

void FUN_00000814(uint param_1)

{
  undefined4 *puVar1;
  undefined4 *puVar2;
  undefined4 *puVar3;
  uint uVar4;
  
  puVar3 = DAT_00000840;
  puVar2 = DAT_00000840;
  for (uVar4 = param_1 >> 2; puVar1 = DAT_00000844, uVar4 != 0; uVar4 = uVar4 - 1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  puVar2 = (undefined4 *)(param_1 + (int)puVar3);
  for (; puVar3 < puVar2; puVar3 = puVar3 + 8) {
    *puVar1 = puVar3;
  }
  DataSynchronizationBarrier(0xf);
  InstructionSynchronizationBarrier(0xf);
  return;
}


