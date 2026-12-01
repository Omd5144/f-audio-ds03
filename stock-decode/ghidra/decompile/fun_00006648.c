/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: HardFault_Handler  entry: 0x00006648
 * Size: 24 bytes   Signature: undefined HardFault_Handler(void)
 */

void HardFault_Handler(void)

{
  undefined4 uVar1;
  uint unaff_lr;
  
  if ((unaff_lr & 4) == 0) {
    uVar1 = getMainStackPointer();
  }
  else {
    uVar1 = getProcessStackPointer();
  }
  FUN_0000e378(uVar1,0);
  return;
}


