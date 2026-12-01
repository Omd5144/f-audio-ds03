/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000b880  entry: 0x0000b880
 * Size: 768 bytes   Signature: undefined FUN_0000b880(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000b880(int param_1,byte param_2)

{
  char cVar1;
  int iVar2;
  byte local_14;
  byte local_d;
  
  if (DAT_200002f6 == '\0') {
    local_d = param_2;
    if (0x7f < param_2) {
      local_d = 0xff;
    }
  }
  else {
    if (param_2 < 0x80) {
      local_14 = param_2 << 1;
    }
    else {
      local_14 = 0xff;
    }
    local_d = local_14;
  }
  if (DAT_200002d5 == '\0') {
    if ((int)(0xff - (uint)local_d) < 0x20) {
      cVar1 = -1 - local_d;
    }
    else {
      cVar1 = ' ';
    }
    local_d = local_d + cVar1;
  }
  else if (DAT_200002d5 == '\x01') {
    if ((int)(0xff - (uint)local_d) < 0x10) {
      cVar1 = -1 - local_d;
    }
    else {
      cVar1 = '\x10';
    }
    local_d = local_d + cVar1;
  }
  FUN_00018e44(s_set_vol____d_0001c1ba,local_d);
  if (_DAT_200002dc == &LAB_00009038_1) {
    if ((((param_1 == 0) || (param_1 == 1)) && (DAT_20000378 != local_d)) &&
       (((iVar2 = FUN_0000d258(0x4a,local_d), iVar2 == 0 &&
         (iVar2 = FUN_0000d258(0x4c,local_d), iVar2 == 0)) &&
        ((iVar2 = FUN_0000d258(0x4e,local_d), iVar2 == 0 &&
         (iVar2 = FUN_0000d258(0x50,local_d), iVar2 == 0)))))) {
      DAT_20000378 = local_d;
    }
    if (((param_1 == 0) || (param_1 == 2)) &&
       ((DAT_20000379 != local_d &&
        ((((iVar2 = FUN_0000d258(0x4b,local_d), iVar2 == 0 &&
           (iVar2 = FUN_0000d258(0x4d,local_d), iVar2 == 0)) &&
          (iVar2 = FUN_0000d258(0x4f,local_d), iVar2 == 0)) &&
         (iVar2 = FUN_0000d258(0x51,local_d), iVar2 == 0)))))) {
      DAT_20000379 = local_d;
    }
  }
  if (_DAT_200002dc == (undefined1 *)0x90391) {
    if ((((param_1 == 0) || (param_1 == 1)) && (DAT_20000378 != local_d)) &&
       (iVar2 = FUN_0000d258(0x4a,local_d), iVar2 == 0)) {
      DAT_20000378 = local_d;
    }
    if (((param_1 == 0) || (param_1 == 2)) &&
       ((DAT_20000379 != local_d && (iVar2 = FUN_0000d258(0x4b,local_d), iVar2 == 0)))) {
      DAT_20000379 = local_d;
    }
  }
  else {
    if (((param_1 == 0) || (param_1 == 1)) &&
       ((DAT_2000033d != local_d && (iVar2 = FUN_0000d258(0xf,local_d), iVar2 == 0)))) {
      DAT_2000033d = local_d;
    }
    if (((param_1 == 0) || (param_1 == 2)) &&
       ((DAT_2000033e != local_d && (iVar2 = FUN_0000d258(0x10,local_d), iVar2 == 0)))) {
      DAT_2000033e = local_d;
    }
  }
  return;
}


