/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00011130  entry: 0x00011130
 * Size: 76 bytes   Signature: undefined FUN_00011130(void)
 */

int FUN_00011130(int param_1,int param_2,uint param_3,uint param_4)

{
  int iVar1;
  int local_c;
  
  local_c = param_2;
  do {
    iVar1 = local_c + -1;
    if (local_c < 1) {
      return 0;
    }
  } while ((*(byte *)(param_1 + iVar1) != param_3) &&
          (local_c = iVar1, *(byte *)(param_1 + iVar1) != param_4));
  return param_1 + iVar1;
}


