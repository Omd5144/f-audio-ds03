/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000026f8  entry: 0x000026f8
 * Size: 32 bytes   Signature: undefined FUN_000026f8(void)
 */

ulonglong FUN_000026f8(uint param_1,uint param_2,uint param_3)

{
  if ((int)param_3 < 0x20) {
    return CONCAT44(param_2 >> (param_3 & 0xff),
                    param_1 >> (param_3 & 0xff) | param_2 << (0x20 - param_3 & 0xff));
  }
  return (ulonglong)(param_2 >> (param_3 - 0x20 & 0xff));
}


