/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000055a0  entry: 0x000055a0
 * Size: 18 bytes   Signature: undefined FUN_000055a0(void)
 */

uint FUN_000055a0(uint param_1)

{
  bool bVar1;
  
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    enableIRQinterrupts((param_1 & 1) == 1);
  }
  return param_1;
}


