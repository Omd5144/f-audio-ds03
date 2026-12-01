/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000012dc  entry: 0x000012dc
 * Size: 26 bytes   Signature: undefined FUN_000012dc(void)
 */

void FUN_000012dc(short param_1)

{
  short sVar1;
  short *psVar2;
  
  psVar2 = DAT_000012fc;
  sVar1 = (short)DAT_000012f8 + param_1 * 0x80;
  *DAT_000012fc = sVar1;
  psVar2[1] = sVar1;
  FUN_00000644();
  FUN_000006b4();
  return;
}


