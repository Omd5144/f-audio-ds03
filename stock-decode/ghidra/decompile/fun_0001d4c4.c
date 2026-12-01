/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d4c4  entry: 0x0001d4c4
 * Size: 34 bytes   Signature: undefined FUN_0001d4c4(void)
 */

void FUN_0001d4c4(uint param_1,byte *param_2,char *param_3,int param_4)

{
  char cVar1;
  
  if (param_1 < *param_2) {
    if (*param_3 == '\0') {
      if (param_4 == 0) {
        *param_2 = *param_2 - 1;
        return;
      }
      return;
    }
    cVar1 = *param_3 + -1;
  }
  else {
    *param_2 = (byte)param_1;
    cVar1 = '\x06';
  }
  *param_3 = cVar1;
  return;
}


