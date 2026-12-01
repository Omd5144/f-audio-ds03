/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00012b10  entry: 0x00012b10
 * Size: 104 bytes   Signature: undefined FUN_00012b10(void)
 */

void FUN_00012b10(int param_1)

{
  uint local_10;
  
  *(undefined1 *)(param_1 + 0x16f) = 0;
  *(undefined1 *)(param_1 + 0x170) = 0;
  *(undefined4 *)(param_1 + 0x148) = 0;
  *(undefined1 *)(param_1 + 0x16e) = 0;
  *(undefined4 *)(param_1 + 0x150) = 0;
  for (local_10 = 0; local_10 < 8; local_10 = local_10 + 1) {
    *(undefined1 *)(local_10 + param_1 + 0x178) = 0xff;
  }
  if (*(int *)(*(int *)(param_1 + 0xe4) + 8) != 0) {
    (**(code **)(*(int *)(param_1 + 0xe4) + 8))(*(undefined4 *)(param_1 + 0x134));
  }
  return;
}


