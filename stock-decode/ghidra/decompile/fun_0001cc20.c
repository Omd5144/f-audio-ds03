/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001cc20  entry: 0x0001cc20
 * Size: 60 bytes   Signature: undefined FUN_0001cc20(void)
 */

void FUN_0001cc20(undefined4 param_1,undefined4 param_2)

{
  if (*DAT_0001cc94 != '\0') {
    *DAT_0001cc94 = '\0';
    FUN_0000870c(param_1,param_2);
  }
  FUN_00019f72(param_1);
  return;
}


