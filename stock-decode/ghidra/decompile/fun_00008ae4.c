/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00008ae4  entry: 0x00008ae4
 * Size: 34 bytes   Signature: undefined FUN_00008ae4(void)
 */

uint FUN_00008ae4(uint param_1)

{
  uint uVar1;
  
  param_1 = param_1 & 7;
  if (param_1 < 5) {
    if (param_1 == 0) {
      param_1 = 7;
    }
    return param_1;
  }
  uVar1 = 7;
  if (param_1 == 7) {
    uVar1 = 6;
  }
  if (param_1 == 6) {
    uVar1 = 5;
  }
  return uVar1;
}


