/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000010d8  entry: 0x000010d8
 * Size: 42 bytes   Signature: undefined FUN_000010d8(void)
 */

uint FUN_000010d8(byte *param_1)

{
  uint uVar1;
  
  if (((-1 < (int)((uint)*param_1 << 0x1e)) || (param_1[0xc] != 0)) ||
     (*(int *)(param_1 + 0x14) == 0)) {
    return 0;
  }
  uVar1 = *DAT_00001104 - *(int *)(param_1 + 0x14);
  if (DAT_00001108 < uVar1) {
    uVar1 = 0x20;
  }
  else {
    uVar1 = uVar1 / DAT_0000110c;
  }
  return uVar1;
}


