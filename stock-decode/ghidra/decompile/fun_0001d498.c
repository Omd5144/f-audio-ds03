/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d498  entry: 0x0001d498
 * Size: 44 bytes   Signature: undefined FUN_0001d498(void)
 */

uint FUN_0001d498(uint param_1)

{
  uint uVar1;
  int iVar2;
  
  if (param_1 < 0x2000) {
    return 0;
  }
  iVar2 = 0x26;
  if (param_1 < (uint)(0xb5 << (0x18U - LZCOUNT(param_1) & 0xff))) {
    iVar2 = 0x25;
  }
  uVar1 = iVar2 + LZCOUNT(param_1) * -2;
  if (0x13 < uVar1) {
    uVar1 = 0x14;
  }
  return uVar1;
}


