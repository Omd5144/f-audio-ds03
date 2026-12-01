/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000aba0  entry: 0x0000aba0
 * Size: 1180 bytes   Signature: undefined FUN_0000aba0(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000aba0(int param_1,uint param_2)

{
  int iVar1;
  char cVar2;
  bool bVar3;
  bool local_14;
  bool local_12;
  byte local_11;
  uint local_10;
  int local_c;
  
  local_10 = param_2;
  local_c = param_1;
  if ((_DAT_200002dc == &LAB_00009038_1) || (_DAT_200002dc == (undefined *)0x90391)) {
    local_11 = 0xc0;
    if (0x2b10ff < param_2) {
      local_11 = 0x42;
    }
    if ((DAT_20000367 != local_11) && (iVar1 = FUN_0000d258(0x39,local_11), iVar1 == 0)) {
      DAT_20000367 = local_11;
    }
    bVar3 = local_c == local_10 * 0x40;
    local_12 = local_10 < 0x2b1100 && (bVar3 || 0x5dc00 < local_10);
    if (local_10 < 0x2b1100 && (bVar3 || 0x5dc00 < local_10)) {
      local_11 = DAT_2000032e | 0x40;
    }
    else {
      local_11 = DAT_2000032e & 0xbf;
    }
    if ((local_11 != DAT_2000032e) && (iVar1 = FUN_0000d258(0,local_11), iVar1 == 0)) {
      DAT_2000032e = local_11;
    }
    if (local_12) {
      local_11 = DAT_2000032f & 0xbf;
    }
    else {
      local_11 = DAT_2000032f | 0x40;
    }
    if (local_10 < 0x2b1100) {
      local_11 = (local_11 & 0xf0) + 1;
    }
    else {
      local_11 = (local_11 & 0xf0) + 2;
    }
    if ((local_11 != DAT_2000032f) && (iVar1 = FUN_0000d258(1,local_11), iVar1 == 0)) {
      DAT_2000032f = local_11;
    }
    if ((_DAT_200002dc == (undefined *)0x90391) &&
       (FUN_0000d238(0x3a,&local_11), -1 < (int)((uint)local_11 * 0x2000000))) {
      FUN_0000d258(0x3a,local_11 | 0x40);
    }
  }
  else {
    local_11 = 0x80;
    if (0x2b10ff < param_2) {
      local_11 = 0x83;
    }
    if ((DAT_2000032f != local_11) && (iVar1 = FUN_0000d258(1,local_11), iVar1 == 0)) {
      DAT_2000032f = local_11;
    }
    if (local_10 < 0x2b1100) {
      iVar1 = local_10 * -0x80;
    }
    else {
      iVar1 = local_10 * -2;
    }
    local_14 = local_c + iVar1 == 0;
    if (local_14) {
      if (-1 < (int)((uint)DAT_20000338 * 0x8000000)) {
        local_11 = DAT_20000338 | 0x10;
        iVar1 = FUN_0000d258(10,local_11);
        if (iVar1 == 0) {
          DAT_20000338 = local_11;
        }
      }
    }
    else if ((int)((uint)DAT_20000338 * 0x8000000) < 0) {
      local_11 = DAT_20000338 & 0xef;
      iVar1 = FUN_0000d258(10,local_11);
      if (iVar1 == 0) {
        DAT_20000338 = local_11;
      }
    }
    if ((_DAT_200002dc == &DAT_00009028) || (_DAT_200002dc == &DAT_00009018)) {
      cVar2 = '\x02';
      if (DAT_200002d8 != '\0') {
        cVar2 = '\x01';
      }
      local_11 = (DAT_20000339 & 0xfc) + cVar2;
      if ((DAT_20000339 != local_11) && (iVar1 = FUN_0000d258(0xb,local_11), iVar1 == 0)) {
        DAT_20000339 = local_11;
      }
    }
    else if (_DAT_200002dc == &LAB_00009038) {
      cVar2 = '\x04';
      if (DAT_200002d8 != '\0') {
        cVar2 = '\x01';
      }
      local_11 = (DAT_20000330 & 0xf0) + cVar2;
      if ((DAT_20000330 != local_11) && (iVar1 = FUN_0000d258(2,local_11), iVar1 == 0)) {
        DAT_20000330 = local_11;
      }
    }
    else if ((_DAT_200002dc == &LAB_00009118) || (_DAT_200002dc == &LAB_00009218)) {
      cVar2 = '\x04';
      if (DAT_200002d8 != '\0') {
        cVar2 = '\x01';
      }
      local_11 = (DAT_20000330 & 0xf0) + cVar2;
      if ((DAT_20000330 != local_11) && (iVar1 = FUN_0000d258(2,local_11), iVar1 == 0)) {
        DAT_20000330 = local_11;
      }
    }
  }
  return;
}


