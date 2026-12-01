/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00011370  entry: 0x00011370
 * Size: 66 bytes   Signature: undefined FUN_00011370(void)
 */

char * FUN_00011370(char *param_1,int *param_2)

{
  char *local_4;
  
  local_4 = param_1;
  while ((0 < *param_2 && ((*local_4 == ' ' || (*local_4 == '\t'))))) {
    local_4 = local_4 + 1;
    *param_2 = *param_2 + -1;
  }
  return local_4;
}


