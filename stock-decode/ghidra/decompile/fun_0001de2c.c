/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001de2c  entry: 0x0001de2c
 * Size: 36 bytes   Signature: undefined FUN_0001de2c(void)
 */

void FUN_0001de2c(undefined4 param_1)

{
  *DAT_0001de50 = 0;
  FUN_0000a0a8(0x50);
  FUN_00009fe8(0x50);
                    /* WARNING: Could not recover jumptable at 0x0001de4e. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_0001de54)(param_1);
  return;
}


