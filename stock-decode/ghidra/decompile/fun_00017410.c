/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017410  entry: 0x00017410
 * Size: 26 bytes   Signature: undefined FUN_00017410(void)
 */

byte FUN_00017410(char param_1)

{
  return (param_1 >> 7) * -0x1b ^ param_1 << 1;
}


