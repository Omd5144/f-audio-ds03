/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00001a48  entry: 0x00001a48
 * Size: 1668 bytes   Signature: undefined FUN_00001a48(void)
 */

void FUN_00001a48(void)

{
  char cVar1;
  char cVar2;
  char cVar3;
  undefined1 uVar4;
  int *piVar5;
  code *pcVar6;
  undefined1 uVar7;
  int iVar8;
  undefined4 uVar9;
  int iVar10;
  uint uVar11;
  uint uVar12;
  byte bVar13;
  int iVar14;
  int *piVar15;
  uint uVar16;
  int iVar17;
  int iVar18;
  int iVar19;
  uint uVar20;
  bool bVar21;
  bool bVar22;
  
  FUN_000007fc();
  piVar15 = DAT_00001cec;
  if (*(char *)((int)DAT_00001cec + 0x23) != '\0') {
    return;
  }
  iVar18 = *DAT_00001cf0;
  uVar11 = DAT_00001cf4[0x11];
  uVar12 = DAT_00001cf4[5];
  if ((*DAT_00001cf4 & 1) == 0) {
    uVar16 = 0;
  }
  else if ((DAT_00001cf4[0x19] & 0x800) + (uVar11 & 1) == 0) {
    uVar16 = (uint)(uVar12 >> 0x19 != 0);
  }
  else {
    uVar16 = 1;
  }
  iVar17 = -((int)(DAT_00001cf4[1] << 0x19) >> 0x1f);
  uVar20 = uVar16 & (uVar11 & 0xff) >> 7;
  uVar7 = (undefined1)iVar17;
  uVar4 = (undefined1)uVar20;
  bVar13 = (byte)(uVar12 >> 0x19);
  if ((char)DAT_00001cec[0xf] == '\0') {
    *(undefined1 *)(DAT_00001cec + 0xf) = 1;
    *(char *)(piVar15 + 0xd) = (char)uVar16;
    *(undefined1 *)((int)piVar15 + 0x35) = uVar4;
    *(byte *)((int)piVar15 + 0x33) = bVar13;
    *(undefined1 *)((int)piVar15 + 0x3a) = uVar7;
    uVar7 = 2;
    if (uVar12 < 0x2000000) {
      uVar7 = 1;
    }
    if (uVar20 != 0) {
      uVar7 = 3;
    }
    if (uVar16 == 0) {
      uVar7 = 0;
    }
    *(undefined1 *)((int)piVar15 + 0x32) = uVar7;
    return;
  }
  if (((iVar17 != 0) && (*(char *)((int)DAT_00001cec + 0x3a) == '\0')) &&
     (*(char *)((int)DAT_00001cec + 0x3b) == '\0')) {
    *(undefined1 *)((int)DAT_00001cec + 0x3b) = 1;
    *(undefined1 *)((int)piVar15 + 0x3d) = 1;
    if ((short)piVar15[3] != -1) {
      *(short *)(piVar15 + 3) = (short)piVar15[3] + 1;
    }
    FUN_000008e8(iVar18,1);
  }
  *(undefined1 *)((int)piVar15 + 0x3a) = uVar7;
  if (*(byte *)(piVar15 + 0xd) == uVar16) {
    if (uVar16 == 0) goto LAB_00001ba4;
LAB_00001b4e:
    if ((*(char *)((int)piVar15 + 0x33) == '\0') || (uVar12 >> 0x19 != 0)) goto LAB_00001ba4;
    bVar22 = true;
    if (*(char *)((int)piVar15 + 0x3b) == '\0') {
      *(undefined1 *)((int)piVar15 + 0x3b) = 1;
      *(undefined1 *)((int)piVar15 + 0x3d) = 1;
      if ((short)piVar15[3] != -1) {
        *(short *)(piVar15 + 3) = (short)piVar15[3] + 1;
      }
      FUN_000008e8(iVar18,1);
    }
LAB_00001bb8:
    if (*(byte *)((int)piVar15 + 0x35) != uVar20) {
      if ((int)(uVar11 << 0x18) < 0) {
        *(undefined1 *)((int)piVar15 + 0x3d) = 2;
        if (*(short *)((int)piVar15 + 0xe) != -1) {
          *(short *)((int)piVar15 + 0xe) = *(short *)((int)piVar15 + 0xe) + 1;
        }
        FUN_000008e8(iVar18,0);
      }
      else {
        *(undefined1 *)((int)piVar15 + 0x3d) = 3;
        if ((short)piVar15[4] != -1) {
          *(short *)(piVar15 + 4) = (short)piVar15[4] + 1;
        }
        *(undefined1 *)(piVar15 + 0xb) = 0;
        *(undefined1 *)((int)piVar15 + 0x36) = 1;
        *(char *)((int)piVar15 + 0x37) = (char)piVar15[0xe];
        *(undefined1 *)((int)piVar15 + 0x39) = 0;
        *(undefined1 *)((int)piVar15 + 0x29) = 0;
        *piVar15 = DAT_00001cf8 + iVar18;
        piVar15[1] = DAT_00001cfc + iVar18;
      }
    }
    uVar7 = 2;
    *(char *)(piVar15 + 0xd) = (char)uVar16;
    *(undefined1 *)((int)piVar15 + 0x35) = uVar4;
    *(byte *)((int)piVar15 + 0x33) = bVar13;
    if (bVar22) {
      uVar7 = 1;
    }
    if ((int)(uVar11 << 0x18) < 0) {
      uVar7 = 3;
    }
  }
  else {
    if (uVar16 != 0) {
      *(undefined1 *)((int)piVar15 + 0x3d) = 5;
      if ((short)piVar15[5] != -1) {
        *(short *)(piVar15 + 5) = (short)piVar15[5] + 1;
      }
      *(undefined1 *)((int)piVar15 + 0x36) = 1;
      *(undefined1 *)((int)piVar15 + 0x39) = 0;
      *piVar15 = DAT_00001cf8 + iVar18;
      piVar15[1] = DAT_00001cfc + iVar18;
      goto LAB_00001b4e;
    }
    *(undefined1 *)((int)piVar15 + 0x3d) = 4;
    if (*(short *)((int)piVar15 + 0x12) != -1) {
      *(short *)((int)piVar15 + 0x12) = *(short *)((int)piVar15 + 0x12) + 1;
    }
    FUN_000008e8(iVar18,1);
LAB_00001ba4:
    uVar7 = 0;
    bVar22 = uVar12 < 0x2000000;
    if (!bVar22) {
      *(undefined1 *)((int)piVar15 + 0x3b) = 0;
    }
    if (uVar16 != 0) goto LAB_00001bb8;
    *(undefined1 *)(piVar15 + 0xd) = 0;
    *(undefined1 *)((int)piVar15 + 0x35) = uVar4;
    *(byte *)((int)piVar15 + 0x33) = bVar13;
  }
  *(undefined1 *)((int)piVar15 + 0x32) = uVar7;
  if (((*(char *)((int)piVar15 + 0x37) == '\0') ||
      ((((char)piVar15[0xe] == '\0' || (~uVar16 & 1) != 0) || uVar20 != 0) || bVar22)) ||
     (*(char *)((int)piVar15 + 0x39) != '\0')) {
    return;
  }
  iVar17 = FUN_00000720();
  if ((iVar17 != 0) && (*(char *)((int)piVar15 + 0x2a) != '\0')) {
    *(undefined1 *)((int)piVar15 + 0x36) = 0;
    *(undefined1 *)((int)piVar15 + 0x37) = 0;
    *(undefined1 *)(piVar15 + 0xe) = 0;
    *(undefined1 *)((int)piVar15 + 0x39) = 0;
    return;
  }
  if (iVar18 - *piVar15 < 0) {
    return;
  }
  iVar17 = *DAT_00001d00;
  if ((undefined *)(iVar17 + DAT_00001d04) < &DAT_00001f40 + DAT_00001d04) {
    if (iVar18 - piVar15[1] < 0) {
      return;
    }
    iVar17 = piVar15[-6];
    if ((undefined *)(DAT_00001d04 + iVar17) < &DAT_00001f40 + DAT_00001d04) {
      return;
    }
  }
  *(undefined1 *)((int)piVar15 + 0x39) = 1;
  *(undefined1 *)((int)piVar15 + 0x3d) = 6;
  if (*(short *)((int)piVar15 + 0x16) != -1) {
    *(short *)((int)piVar15 + 0x16) = *(short *)((int)piVar15 + 0x16) + 1;
  }
  FUN_000007fc();
  piVar15 = DAT_00000cec;
  iVar10 = *DAT_00000ce8;
  cVar1 = *(char *)((int)DAT_00000cec + 0x4e);
  iVar18 = DAT_00000cec[0x11];
  bVar13 = *(byte *)((int)DAT_00000cec + 0x5b);
  *(undefined1 *)(DAT_00000cec + 0x11) = 0;
  *(byte *)((int)piVar15 + 0x5b) = *(byte *)((int)piVar15 + 0x5b) & 0xfe;
  uVar11 = FUN_00000d9c();
  piVar5 = DAT_00000cf0;
  cVar2 = *(char *)((int)DAT_00000cf0 + 0x2a);
  if ((piVar15[4] != 0) && (DAT_00000cf4 <= (uint)(iVar10 - piVar15[4]))) {
    *(undefined1 *)((int)piVar15 + 0x45) = 0;
    *(undefined1 *)((int)piVar15 + 0x46) = 0;
  }
  if ((short)piVar15[8] != -1) {
    *(short *)(piVar15 + 8) = (short)piVar15[8] + 1;
  }
  *(undefined1 *)((int)piVar15 + 0x3b) = 1;
  if ((*piVar15 == iVar17) && (*(byte *)((int)piVar15 + 0x3a) == uVar11)) {
    if (uVar11 == 0) {
      bVar22 = *(char *)((int)piVar15 + 0x43) == cVar2;
    }
    else {
      bVar22 = true;
    }
  }
  else {
    bVar22 = false;
  }
  iVar14 = piVar15[2];
  iVar19 = piVar15[2];
  if ((bVar13 & 1) != 0) {
    FUN_0001d2dc(iVar17);
    piVar15 = DAT_00000d84;
    goto LAB_00000d72;
  }
  if ((bool)(cVar1 == '\0' & bVar22)) {
    iVar8 = FUN_00000720();
    piVar15 = DAT_00000d84;
    if (iVar8 != 0) {
      if ((char)iVar18 != '\0') {
        FUN_00000644();
        uVar9 = 0x2000;
        if (*(char *)((int)piVar15 + 0x46) == '\0') {
          uVar9 = 0x1000;
        }
        FUN_00000814(uVar9);
        uVar9 = 0xe;
        if (*(char *)((int)piVar15 + 0x46) == '\0') {
          uVar9 = 7;
        }
        (*DAT_00000d88)(uVar9);
        FUN_000006b4();
      }
      if (*(char *)((int)piVar15 + 0x3e) != -1) {
        *(char *)((int)piVar15 + 0x3e) = *(char *)((int)piVar15 + 0x3e) + '\x01';
      }
      *(undefined1 *)((int)piVar15 + 0x42) = 1;
      *(undefined1 *)((int)piVar15 + 0x41) = 0;
      *(undefined1 *)((int)piVar15 + 0x59) = 0;
      piVar15[0x17] = iVar10;
      *(undefined1 *)(piVar15 + 0x10) = 0;
LAB_00000a9a:
      *(undefined1 *)((int)piVar15 + 0x4e) = 0;
      *(undefined1 *)((int)piVar15 + 0x4f) = 0;
      *(undefined1 *)(piVar15 + 0x14) = 0;
      *(undefined1 *)((int)piVar15 + 0x51) = 0;
      goto LAB_00000d72;
    }
    if (((iVar19 != 0) && ((uint)(iVar10 - iVar14) <= DAT_00000d8c)) && (*DAT_00000d90 != 0)) {
      FUN_00000644();
      FUN_00000dc0();
      piVar15 = DAT_00000d84;
      uVar9 = 0x2000;
      if (*(char *)((int)DAT_00000d84 + 0x46) == '\0') {
        uVar9 = 0x1000;
      }
      FUN_00000814(uVar9);
      FUN_0000d290(iVar17,DAT_00000d94,0x10000,DAT_00000d98);
      uVar9 = 0x14;
      if (*(char *)((int)piVar15 + 0x46) == '\0') {
        uVar9 = 10;
      }
      (*DAT_00000d88)(uVar9);
      iVar18 = FUN_0001d438();
      if (iVar18 != 0) {
        FUN_000006b4();
        if (*(char *)((int)piVar15 + 0x3d) != -1) {
          *(char *)((int)piVar15 + 0x3d) = *(char *)((int)piVar15 + 0x3d) + '\x01';
        }
        *(undefined1 *)((int)piVar15 + 0x41) = 0;
        *(undefined1 *)((int)piVar15 + 0x59) = 0;
        piVar15[0x17] = iVar10;
        *(undefined1 *)(piVar15 + 0x10) = 0;
        *(undefined1 *)((int)piVar15 + 0x42) = 1;
        goto LAB_00000a9a;
      }
      *(undefined1 *)(piVar15 + 0x10) = 2;
    }
  }
  piVar15 = DAT_00000d84;
  if ((bVar22) &&
     (*(undefined1 *)((int)DAT_00000d84 + 0x41) = 1, *(char *)((int)piVar15 + 0x3f) != -1)) {
    *(char *)((int)piVar15 + 0x3f) = *(char *)((int)piVar15 + 0x3f) + '\x01';
  }
  if (*piVar15 == 0) {
    bVar22 = true;
  }
  else {
    bVar22 = *(byte *)((int)piVar15 + 0x3a) == uVar11;
  }
  if (*piVar15 == 0) {
    bVar21 = false;
  }
  else {
    bVar21 = *piVar15 != iVar17;
  }
  if ((bVar22) || (*(char *)((int)piVar15 + 0x49) == -1)) {
    if ((bVar21) && ((char)piVar15[0x12] != -1)) {
      *(char *)(piVar15 + 0x12) = (char)piVar15[0x12] + '\x01';
    }
  }
  else {
    *(char *)((int)piVar15 + 0x49) = *(char *)((int)piVar15 + 0x49) + '\x01';
  }
  FUN_00000644();
  pcVar6 = DAT_00000d88;
  bVar13 = 0;
  for (uVar12 = 0; piVar15 = DAT_00000d84, uVar12 < 4; uVar12 = uVar12 + 1) {
    cVar3 = *(char *)((int)piVar5 + 0x2a);
    if (((*piVar5 == iVar17) && (uVar16 = FUN_00000d9c(), uVar16 == uVar11)) &&
       ((uVar11 != 0 || (cVar3 == cVar2)))) {
      bVar13 = bVar13 + 1;
    }
    (*pcVar6)(1);
  }
  if (bVar13 < 3) {
    *(undefined1 *)(DAT_00000d84 + 0x10) = 1;
  }
  iVar18 = iVar17;
  if (*piVar15 != 0) {
    iVar18 = *piVar15;
  }
  FUN_0000d608(iVar18);
  FUN_000008dc();
  uVar9 = 6;
  if (bVar22) {
    uVar9 = 2;
  }
  (*pcVar6)(uVar9);
  iVar18 = FUN_0000aaa0(iVar17);
  FUN_000030d0();
  (*pcVar6)(1);
  FUN_0000aba0(iVar18,iVar17);
  if ((short)piVar15[0xe] != -1) {
    *(short *)(piVar15 + 0xe) = (short)piVar15[0xe] + 1;
  }
  uVar9 = 3;
  if (bVar21) {
    uVar9 = 6;
  }
  if (!bVar22) {
    uVar9 = 10;
  }
  (*pcVar6)(uVar9);
  FUN_00000dc0();
  FUN_0000d6c0(iVar18,iVar17,0);
  (*pcVar6)(2);
  uVar9 = 0x2000;
  if (bVar22) {
    uVar9 = 0x1000;
  }
  if (*(char *)((int)piVar15 + 0x46) != '\0') {
    uVar9 = 0x2000;
  }
  if (cVar1 != '\0') {
    uVar9 = 0x2000;
  }
  FUN_00000814(uVar9);
  FUN_0000d290(iVar17,DAT_00000d94,0x10000,DAT_00000d98);
  if (bVar22) {
    uVar9 = 0x14;
    if (cVar1 == '\0') {
      uVar9 = 0xe;
    }
    if (bVar21) {
      uVar9 = 0x14;
    }
    if (*(char *)((int)piVar15 + 0x46) != '\0') {
      uVar9 = 0x14;
    }
  }
  else {
    uVar9 = 0x1a;
  }
  (*pcVar6)(uVar9);
  iVar10 = FUN_0001d438();
  if (iVar10 == 0) {
    *(undefined1 *)(piVar15 + 0x10) = 3;
    *(undefined1 *)((int)piVar15 + 0x41) = 1;
    *(undefined1 *)((int)piVar15 + 0x42) = 0;
  }
  else {
    FUN_000006b4();
    *(undefined1 *)((int)piVar15 + 0x41) = 0;
    *(undefined1 *)((int)piVar15 + 0x59) = 0;
    *(undefined1 *)((int)piVar15 + 0x42) = 1;
    piVar15[0x17] = *DAT_00000d80;
    if ((char)piVar15[0x10] != '\x01') {
      *(undefined1 *)(piVar15 + 0x10) = 0;
    }
    *(undefined1 *)((int)piVar15 + 0x4e) = 0;
    *(undefined1 *)((int)piVar15 + 0x4f) = 0;
    *(undefined1 *)(piVar15 + 0x14) = 0;
    *(undefined1 *)((int)piVar15 + 0x51) = 0;
  }
  *piVar15 = iVar17;
  piVar15[1] = iVar18;
  *(char *)((int)piVar15 + 0x3a) = (char)uVar11;
  *(char *)((int)piVar15 + 0x43) = cVar2;
  if ((char)piVar15[0xf] != -1) {
    *(char *)(piVar15 + 0xf) = (char)piVar15[0xf] + '\x01';
  }
LAB_00000d72:
  *(undefined1 *)((int)piVar15 + 0x3b) = 0;
  return;
}


