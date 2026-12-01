/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000011fc  entry: 0x000011fc
 * Size: 46 bytes   Signature: undefined FUN_000011fc(void)
 */

undefined4 FUN_000011fc(byte *param_1)

{
  byte bVar1;
  
  if ((((uint)(int)*DAT_0000122c < 0x80000000) || ((uint)(int)DAT_0000122c[0x3c] < 0x80000000)) ||
     (bVar1 = (byte)((int)DAT_0000122c[0x3c] << 1) & 0xf0 |
              (byte)((uint)(int)*DAT_0000122c >> 3) & 0xf, 0x80 < bVar1)) {
    return 0;
  }
  *param_1 = bVar1;
  return 1;
}


