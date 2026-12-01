/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00006900  entry: 0x00006900
 * Size: 56 bytes   Signature: undefined FUN_00006900(void)
 */

void FUN_00006900(uint *param_1,uint param_2,undefined4 *param_3,undefined4 param_4,
                 undefined4 param_5,uint param_6)

{
  *param_1 = param_2 & 7 | (param_6 & 1) << 4;
  if (param_3 != (undefined4 *)0x0) {
    *param_3 = param_4;
  }
  return;
}


