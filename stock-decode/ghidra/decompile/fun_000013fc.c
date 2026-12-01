/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000013fc  entry: 0x000013fc
 * Size: 48 bytes   Signature: undefined FUN_000013fc(void)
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

void FUN_000013fc(short param_1)

{
  short sVar1;
  short *psVar2;
  char cVar3;
  uint uVar4;
  int iVar5;
  byte bStack_14;
  byte bStack_d;
  
  psVar2 = DAT_00001430;
  sVar1 = (short)DAT_0000142c + param_1 * 0x80;
  *DAT_00001430 = sVar1;
  psVar2[1] = sVar1;
  uVar4 = FUN_0000a9d8((int)sVar1);
  FUN_0000b880(1,uVar4);
  bStack_d = (byte)uVar4;
  if (DAT_200002f6 == '\0') {
    if (0x7f < bStack_d) {
      bStack_d = 0xff;
    }
  }
  else {
    if (bStack_d < 0x80) {
      bStack_14 = (byte)((uVar4 & 0xff) << 1);
    }
    else {
      bStack_14 = 0xff;
    }
    bStack_d = bStack_14;
  }
  if (DAT_200002d5 == '\0') {
    if ((int)(0xff - (uint)bStack_d) < 0x20) {
      cVar3 = -1 - bStack_d;
    }
    else {
      cVar3 = ' ';
    }
    bStack_d = bStack_d + cVar3;
  }
  else if (DAT_200002d5 == '\x01') {
    if ((int)(0xff - (uint)bStack_d) < 0x10) {
      cVar3 = -1 - bStack_d;
    }
    else {
      cVar3 = '\x10';
    }
    bStack_d = bStack_d + cVar3;
  }
  FUN_00018e44(s_set_vol____d_0001c1ba,bStack_d);
  if (((((_DAT_200002dc == &LAB_00009038_1) && (DAT_20000379 != bStack_d)) &&
       (iVar5 = FUN_0000d258(0x4b,bStack_d), iVar5 == 0)) &&
      ((iVar5 = FUN_0000d258(0x4d,bStack_d), iVar5 == 0 &&
       (iVar5 = FUN_0000d258(0x4f,bStack_d), iVar5 == 0)))) &&
     (iVar5 = FUN_0000d258(0x51,bStack_d), iVar5 == 0)) {
    DAT_20000379 = bStack_d;
  }
  if (_DAT_200002dc == (undefined1 *)0x90391) {
    if ((DAT_20000379 != bStack_d) && (iVar5 = FUN_0000d258(0x4b,bStack_d), iVar5 == 0)) {
      DAT_20000379 = bStack_d;
    }
  }
  else if ((DAT_2000033e != bStack_d) && (iVar5 = FUN_0000d258(0x10,bStack_d), iVar5 == 0)) {
    DAT_2000033e = bStack_d;
  }
  return;
}


