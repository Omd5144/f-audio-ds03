/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000026da  entry: 0x000026da
 * Size: 30 bytes   Signature: undefined FUN_000026da(void)
 */

longlong FUN_000026da(uint param_1,int param_2,uint param_3)

{
  if ((int)param_3 < 0x20) {
    return CONCAT44(param_2 << (param_3 & 0xff) | param_1 >> (0x20 - param_3 & 0xff),
                    param_1 << (param_3 & 0xff));
  }
  return (ulonglong)(param_1 << (param_3 - 0x20 & 0xff)) << 0x20;
}


