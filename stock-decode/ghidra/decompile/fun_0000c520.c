/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000c520  entry: 0x0000c520
 * Size: 524 bytes   Signature: undefined FUN_0000c520(void)
 */

void FUN_0000c520(char param_1)

{
  byte bVar1;
  int iVar2;
  
  if (param_1 == '\0') {
    if ((DAT_20000355 & 3) != 1) {
      bVar1 = (DAT_20000355 & 0xfc) + 1;
      iVar2 = FUN_0000d258(0x27,bVar1);
      if (iVar2 == 0) {
        DAT_20000355 = bVar1;
      }
    }
    if ((DAT_2000035b & 1) != 0) {
      bVar1 = DAT_2000035b & 0xfe;
      FUN_0000d258(0x2d,bVar1);
      iVar2 = FUN_0000d258(0x2d,bVar1);
      if (iVar2 == 0) {
        DAT_2000035b = bVar1;
      }
    }
  }
  else if (param_1 == '\x01') {
    if ((DAT_20000355 & 3) != 1) {
      bVar1 = (DAT_20000355 & 0xfc) + 1;
      iVar2 = FUN_0000d258(0x27,bVar1);
      if (iVar2 == 0) {
        DAT_20000355 = bVar1;
      }
    }
    if ((DAT_2000035b & 1) == 0) {
      bVar1 = DAT_2000035b | 1;
      FUN_0000d258(0x2d,bVar1);
      iVar2 = FUN_0000d258(0x2d,bVar1);
      if (iVar2 == 0) {
        DAT_2000035b = bVar1;
      }
    }
  }
  else {
    if ((DAT_20000355 & 3) != 3) {
      bVar1 = DAT_20000355 | 3;
      iVar2 = FUN_0000d258(0x27,bVar1);
      if (iVar2 == 0) {
        DAT_20000355 = bVar1;
      }
    }
    if ((DAT_2000035b & 1) == 0) {
      bVar1 = DAT_2000035b | 1;
      FUN_0000d258(0x2d,bVar1);
      iVar2 = FUN_0000d258(0x2d,bVar1);
      if (iVar2 == 0) {
        DAT_2000035b = bVar1;
      }
    }
  }
  return;
}


