/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00001f00  entry: 0x00001f00
 * Size: 32 bytes   Signature: undefined FUN_00001f00(void)
 */

void FUN_00001f00(uint param_1,uint param_2)

{
  code *unaff_r7;
  
  (*unaff_r7)(param_1 | 0xb0,0);
  (*unaff_r7)(param_2 & 0xf,0);
  (*unaff_r7)(param_2 >> 4 | 0x10,0);
  return;
}


