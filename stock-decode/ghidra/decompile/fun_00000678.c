/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00000678  entry: 0x00000678
 * Size: 54 bytes   Signature: undefined FUN_00000678(void)
 */

/* WARNING: Removing unreachable block (ram,0x0000ba74) */
/* WARNING: Removing unreachable block (ram,0x0000ba76) */
/* WARNING: Removing unreachable block (ram,0x0000ba8a) */
/* WARNING: Removing unreachable block (ram,0x0000ba98) */
/* WARNING: Removing unreachable block (ram,0x0000baac) */
/* WARNING: Removing unreachable block (ram,0x0000b97a) */
/* WARNING: Removing unreachable block (ram,0x0000b97c) */
/* WARNING: Removing unreachable block (ram,0x0000b990) */
/* WARNING: Removing unreachable block (ram,0x0000b99e) */
/* WARNING: Removing unreachable block (ram,0x0000b9ac) */
/* WARNING: Removing unreachable block (ram,0x0000b9ba) */
/* WARNING: Removing unreachable block (ram,0x0000b9c8) */
/* WARNING: Removing unreachable block (ram,0x0000b9dc) */
/* WARNING: Removing unreachable block (ram,0x0000bb02) */
/* WARNING: Removing unreachable block (ram,0x0000bb04) */
/* WARNING: Removing unreachable block (ram,0x0000bb16) */
/* WARNING: Removing unreachable block (ram,0x0000bb24) */
/* WARNING: Removing unreachable block (ram,0x0000bb36) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00000678(uint param_1)

{
  short sVar1;
  byte bVar2;
  char cVar3;
  undefined4 uVar4;
  int iVar5;
  byte bStack_14;
  
  if (3 < param_1) {
    param_1 = 4;
  }
  sVar1 = DAT_000006b0[1];
  uVar4 = FUN_0000a9d8((int)(short)((short)((int)(param_1 * (*DAT_000006b0 + 0x4000)) / 4) + -0x4000
                                   ));
  FUN_0000b880(1,uVar4);
  bVar2 = FUN_0000a9d8((int)(short)((short)((int)((sVar1 + 0x4000) * param_1) / 4) + -0x4000));
  if (DAT_200002f6 == '\0') {
    if (0x7f < bVar2) {
      bVar2 = 0xff;
    }
  }
  else if (bVar2 < 0x80) {
    bVar2 = bVar2 << 1;
  }
  else {
    bVar2 = 0xff;
  }
  if (DAT_200002d5 == '\0') {
    if ((int)(0xff - (uint)bVar2) < 0x20) {
      cVar3 = -1 - bVar2;
    }
    else {
      cVar3 = ' ';
    }
    bVar2 = bVar2 + cVar3;
  }
  else if (DAT_200002d5 == '\x01') {
    if ((int)(0xff - (uint)bVar2) < 0x10) {
      cVar3 = -1 - bVar2;
    }
    else {
      cVar3 = '\x10';
    }
    bVar2 = bVar2 + cVar3;
  }
  FUN_00018e44(s_set_vol____d_0001c1ba,bVar2);
  if ((_DAT_200002dc == &LAB_00009038_1) && (DAT_20000379 != bVar2)) {
    iVar5 = FUN_0000d258(0x4b,bVar2);
    if (iVar5 == 0) {
      iVar5 = FUN_0000d258(0x4d,bVar2);
      if (iVar5 == 0) {
        iVar5 = FUN_0000d258(0x4f,bVar2);
        if (iVar5 == 0) {
          iVar5 = FUN_0000d258(0x51,bVar2);
          if (iVar5 == 0) {
            DAT_20000379 = bVar2;
          }
        }
      }
    }
  }
  if (_DAT_200002dc == (undefined1 *)0x90391) {
    if (DAT_20000379 != bVar2) {
      iVar5 = FUN_0000d258(0x4b,bVar2);
      if (iVar5 == 0) {
        DAT_20000379 = bVar2;
      }
    }
  }
  else if (DAT_2000033e != bVar2) {
    iVar5 = FUN_0000d258(0x10,bVar2);
    if (iVar5 == 0) {
      DAT_2000033e = bVar2;
    }
  }
  return;
}


