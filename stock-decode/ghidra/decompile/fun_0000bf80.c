/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000bf80  entry: 0x0000bf80
 * Size: 142 bytes   Signature: undefined FUN_0000bf80(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000bf80(char param_1,byte param_2)

{
  if (param_1 == '\0') {
    if ((param_2 & 1) == 0) {
      _DAT_401b8084 = 0x8000000;
    }
    else {
      _DAT_401b8088 = 0x8000000;
    }
    _DAT_401b8004 = _DAT_401b8004 | 0x8000000;
  }
  else {
    if ((param_2 & 1) == 0) {
      _DAT_401b8084 = 0x10000000;
    }
    else {
      _DAT_401b8088 = 0x10000000;
    }
    _DAT_401b8004 = _DAT_401b8004 | 0x10000000;
  }
  return;
}


