/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00000200  entry: 0x00000200
 * Size: 30 bytes   Signature: undefined FUN_00000200(void)
 */

bool FUN_00000200(int param_1,int param_2)

{
  char cVar1;
  
  if (param_2 == 0) {
    cVar1 = *(char *)(param_1 + 0x28);
    if (cVar1 != '\0') {
      cVar1 = cVar1 + -1;
    }
  }
  else {
    cVar1 = 'd';
  }
  *(char *)(param_1 + 0x28) = cVar1;
  return cVar1 != '\0';
}


