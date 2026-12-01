/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: SVCall_Handler  entry: 0x000184d0
 * Size: 88 bytes   Signature: undefined SVCall_Handler(void)
 */

void SVCall_Handler(void)

{
  undefined4 *puVar1;
  uint unaff_lr;
  
  if ((unaff_lr & 4) == 0) {
    puVar1 = (undefined4 *)getMainStackPointer();
  }
  else {
    puVar1 = (undefined4 *)getProcessStackPointer();
  }
  if (*(char *)(puVar1[6] + -2) == '\x01') {
    FUN_000179b8(*puVar1,puVar1[1],puVar1[2],0,puVar1[3]);
  }
  return;
}


