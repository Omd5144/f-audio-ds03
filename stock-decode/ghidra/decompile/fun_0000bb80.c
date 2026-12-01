/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000bb80  entry: 0x0000bb80
 * Size: 396 bytes   Signature: undefined FUN_0000bb80(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WARNING: Restarted to delay deadcode elimination for space: ram */

void FUN_0000bb80(char param_1)

{
  byte bVar1;
  int iVar2;
  char cVar3;
  
  if (_DAT_200002dc == &DAT_00009028) {
    cVar3 = '\x02';
    if (param_1 != '\0') {
      cVar3 = '\x01';
    }
    bVar1 = (DAT_20000339 & 0xfc) + cVar3;
    if ((DAT_20000339 != bVar1) && (iVar2 = FUN_0000d258(0xb,bVar1), iVar2 == 0)) {
      DAT_20000339 = bVar1;
    }
  }
  if (((_DAT_200002dc == &LAB_00009038) || (_DAT_200002dc == &LAB_00009218)) ||
     (_DAT_200002dc == &LAB_00009118)) {
    cVar3 = '\x04';
    if (param_1 != '\0') {
      cVar3 = '\x01';
    }
    bVar1 = (DAT_20000330 & 0xf0) + cVar3;
    if ((DAT_20000330 != bVar1) && (iVar2 = FUN_0000d258(2,bVar1), iVar2 == 0)) {
      DAT_20000330 = bVar1;
    }
  }
  else if ((_DAT_200002dc != &LAB_00009038_1) && (_DAT_200002dc == (undefined *)0x90391)) {
    if (param_1 == '\0') {
      DAT_2000036e = 0;
      DAT_2000036f = 0x21;
    }
    else {
      DAT_2000036e = 0x21;
      DAT_2000036f = 0;
    }
    FUN_0000d258(0x40,DAT_2000036e);
    FUN_0000d258(0x41,DAT_2000036f);
  }
  return;
}


