/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000268e  entry: 0x0000268e
 * Size: 14 bytes   Signature: undefined FUN_0000268e(void)
 */

int FUN_0000268e(char *param_1)

{
  char cVar1;
  char *pcVar3;
  char *pcVar2;
  
  pcVar3 = param_1;
  do {
    pcVar2 = pcVar3 + 1;
    cVar1 = *pcVar3;
    pcVar3 = pcVar2;
  } while (cVar1 != '\0');
  return (int)pcVar2 - (int)(param_1 + 1);
}


