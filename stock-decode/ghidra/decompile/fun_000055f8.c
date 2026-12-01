/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000055f8  entry: 0x000055f8
 * Size: 108 bytes   Signature: undefined FUN_000055f8(void)
 */

void FUN_000055f8(void)

{
  uint uVar1;
  byte local_9;
  
  for (local_9 = 0; local_9 < 2; local_9 = local_9 + 1) {
    if (*(int *)((uint)local_9 * 4 + 0x20008920) != 0) {
      uVar1 = (uint)local_9;
      (**(code **)(uVar1 * 4 + 0x20008928))
                (*(undefined4 *)(uVar1 * 4 + 0x20008930),*(undefined4 *)(uVar1 * 4 + 0x20008920));
    }
  }
  DataSynchronizationBarrier(0xf);
  return;
}


