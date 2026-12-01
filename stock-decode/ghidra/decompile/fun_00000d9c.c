/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00000d9c  entry: 0x00000d9c
 * Size: 30 bytes   Signature: undefined FUN_00000d9c(void)
 */

bool FUN_00000d9c(void)

{
  if ((*DAT_00000dbc == '\x01') && (DAT_00000dbc[1] == '\x02')) {
    return DAT_00000dbc[2] == '\x01';
  }
  return false;
}


