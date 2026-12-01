/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d800  entry: 0x0001d800
 * Size: 24 bytes   Signature: undefined FUN_0001d800(void)
 */

uint FUN_0001d800(uint param_1)

{
  uint uVar1;
  
  for (uVar1 = 0; uVar1 != 0x28; uVar1 = uVar1 + 1) {
    if (*(byte *)(DAT_0001d818 + uVar1) == param_1) goto LAB_0001d814;
  }
  uVar1 = 0;
LAB_0001d814:
  return uVar1 & 0xff;
}


