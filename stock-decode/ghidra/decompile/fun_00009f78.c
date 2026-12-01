/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00009f78  entry: 0x00009f78
 * Size: 50 bytes   Signature: undefined FUN_00009f78(void)
 */

void FUN_00009f78(uint *param_1,uint param_2,uint param_3)

{
  bool bVar1;
  
  do {
    ExclusiveAccess(param_1);
    bVar1 = (bool)hasExclusiveAccess(param_1);
  } while (!bVar1);
  *param_1 = *param_1 & ~param_2 | param_3;
  return;
}


