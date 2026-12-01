/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000870c  entry: 0x0000870c
 * Size: 916 bytes   Signature: undefined FUN_0000870c(void)
 */

void FUN_0000870c(uint *param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  bool bVar3;
  byte *pbVar4;
  byte *pbVar5;
  code *pcVar6;
  undefined *puVar7;
  uint uVar8;
  uint uVar9;
  byte bVar10;
  undefined1 uVar11;
  byte bVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  int iVar16;
  undefined2 uVar17;
  undefined *puVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  int iVar22;
  undefined *puVar23;
  bool bVar24;
  
  pbVar5 = DAT_00008ab0;
  pbVar4 = DAT_00008aac;
  puVar23 = (undefined *)0x0;
  uVar14 = 0;
  if (DAT_000089fc[4] == 0x1e00 && (*DAT_000089fc & 0x7f) == 0x20) {
    uVar14 = 0x1770000;
  }
  if ((*DAT_000089fc & 0x7f) == 0x1e && DAT_000089fc[4] == 0x420) {
    uVar14 = 0x1588800;
  }
  iVar22 = *DAT_00008aa8;
  puVar7 = (undefined *)DAT_00008aa8[0x8d];
  if (uVar14 != 0) {
    puVar23 = (undefined *)(uVar14 / ((*DAT_00008aa4 & 0xffff) + 1));
  }
  bVar12 = DAT_00008aac[1];
  bVar1 = DAT_00008aac[2];
  bVar2 = DAT_00008aac[3];
  *(byte *)(param_1 + 6) = DAT_00008ab0[0x47] & 7;
  if (((pbVar5[0x43] & 0xc0) == 0x80) && ((pbVar5[0x43] & 3) != 3)) {
    bVar10 = pbVar5[0x43] & 3;
  }
  else {
    bVar10 = 0;
  }
  *(byte *)((int)param_1 + 0x1d) = bVar10;
  if (((pbVar5[0x43] & 0xc0) == 0x80) && ((pbVar5[0x43] & 0xc) != 0xc)) {
    uVar11 = (undefined1)((pbVar5[0x43] & 0xf) >> 2);
  }
  else {
    uVar11 = 0;
  }
  *(undefined1 *)((int)param_1 + 0x1e) = uVar11;
  *(char *)((int)param_1 + 0x1f) = (char)((pbVar5[0x43] & 0x3f) >> 5);
  *(char *)(param_1 + 8) = (char)((*pbVar5 & 0x7f) >> 6);
  *(byte *)((int)param_1 + 0x19) = *pbVar5 & 3;
  *(char *)((int)param_1 + 0x1a) = (char)((*pbVar5 & 0xf) >> 2);
  *(char *)((int)param_1 + 0x1b) = (char)((*pbVar5 & 0x3f) >> 4);
  *(byte *)(param_1 + 7) = pbVar5[0xb] & 7;
  bVar10 = *pbVar4;
  *(undefined2 *)(param_1 + 1) = *(undefined2 *)(pbVar5 + 0x55);
  *(byte *)((int)param_1 + 10) = bVar10;
  *(undefined2 *)((int)param_1 + 6) = *(undefined2 *)(pbVar5 + 0x57);
  if ((bVar12 == 1) && (bVar1 == 2 && bVar2 == 1)) {
    if (puVar7 == DAT_00008ab4) {
      uVar17 = 0x40;
    }
    else if (puVar7 == DAT_00008ab8) {
      uVar17 = 0x200;
    }
    else if (puVar7 == DAT_00008abc) {
      uVar17 = 0x100;
    }
    else {
      if (puVar7 != DAT_00008ac0) goto LAB_0000882c;
      uVar17 = 0x80;
    }
    bVar3 = true;
    *(undefined1 *)((int)param_1 + 0xe) = 1;
    *(undefined2 *)(param_1 + 2) = uVar17;
LAB_00008886:
    puVar18 = puVar23;
  }
  else {
LAB_0000882c:
    *(undefined1 *)((int)param_1 + 0xe) = 0;
    *(undefined2 *)(param_1 + 2) = 0;
    bVar3 = false;
    if ((((bVar10 | 8) != 0x18) && (bVar10 != 0x20)) ||
       (puVar18 = puVar7, DAT_00008ac4 <= puVar7 + -8000)) goto LAB_00008886;
  }
  bVar24 = false;
  *param_1 = (uint)puVar18;
  *(undefined2 *)(param_1 + 3) = 0;
  *(byte *)((int)param_1 + 0x17) = *(byte *)((int)param_1 + 0x17) ^ 1;
  uVar14 = DAT_00008ac8 + iVar22;
  if (*DAT_00008acc != 0) {
    if ((bVar3) || ((bVar10 | 8) == 0x18)) {
      if (&DAT_00001f40 <= puVar7) goto LAB_000088c4;
      bVar24 = false;
    }
    else {
      bVar24 = false;
      if ((bVar10 == 0x20) && (0x7c < (uint)puVar7 >> 6)) {
LAB_000088c4:
        bVar24 = puVar7 < &DAT_00001f40 + (int)DAT_00008ac4;
      }
    }
  }
  if ((*DAT_00008ad0 != '\0') && (puVar18 != (undefined *)0x0)) {
    bVar24 = true;
  }
  uVar8 = FUN_00000200(param_1,bVar24);
  bVar12 = (byte)uVar8;
  *(byte *)((int)param_1 + 0xd) = bVar12;
  if (*(char *)((int)param_1 + 0xe) != '\0') {
    *(byte *)((int)param_1 + 0xb) = bVar12;
    *(undefined4 *)((int)param_1 + 0x13) = 0;
    *(undefined4 *)((int)param_1 + 0xf) = 0;
    if ((uVar8 & 0xff) != 0) {
      bVar12 = 1;
    }
    *(byte *)(param_1 + 3) = bVar12 & param_2 != 0;
    return;
  }
  uVar15 = *param_1;
  if ((uVar15 == 0) || (uVar13 = (uint)(byte)(*(char *)((int)param_1 + 10) - 0x10), 0x10 < uVar13))
  {
    bVar12 = 0;
  }
  else {
    bVar12 = (byte)(DAT_00008ad4 >> uVar13);
  }
  *(byte *)((int)param_1 + 0xb) = bVar12 & 1;
  if (uVar8 == 0) {
    return;
  }
  if (param_2 == 0) {
    return;
  }
  *(undefined1 *)(param_1 + 3) = 1;
  pcVar6 = DAT_00008ae0;
  if ((iVar22 + 0x180U & 0x3ff) != 0 || 0x3c00 < uVar14) {
    return;
  }
  uVar8 = iVar22 + 0x3578;
  uVar13 = 0;
  uVar14 = uVar15 / 0x3200;
  if (0xf < uVar14) {
    uVar14 = 0x10;
  }
  iVar22 = uVar14 * 0x3ff8;
  if (uVar15 < 0x3200) {
    iVar22 = 0x3ff8;
  }
  uVar19 = 0;
  uVar15 = 0;
  uVar14 = 0;
  for (iVar16 = 0x80; iVar16 != 0; iVar16 = iVar16 + -1) {
    uVar20 = *(uint *)((uVar8 & 0x3fff) + DAT_00008adc);
    uVar9 = uVar20;
    if ((int)uVar20 < 0) {
      uVar9 = -uVar20;
    }
    uVar21 = DAT_00008ad8;
    if (uVar20 != 0x80000000) {
      uVar21 = uVar9 >> 8;
    }
    if (uVar14 < uVar21) {
      uVar14 = uVar21;
    }
    uVar20 = *(uint *)((uVar8 & 0x3fff) + DAT_00008adc + 4);
    uVar9 = uVar20;
    if ((int)uVar20 < 0) {
      uVar9 = -uVar20;
    }
    uVar19 = uVar19 + uVar21;
    uVar8 = uVar8 + iVar22;
    uVar21 = DAT_00008ad8;
    if (uVar20 != 0x80000000) {
      uVar21 = uVar9 >> 8;
    }
    if (uVar15 < uVar21) {
      uVar15 = uVar21;
    }
    uVar13 = uVar13 + uVar21;
  }
  uVar19 = (*DAT_00008ae0)(uVar19 >> 7);
  uVar13 = (*pcVar6)(uVar13 >> 7);
  uVar9 = (*pcVar6)(uVar14);
  uVar14 = UnsignedSaturate((uVar9 & 0xff) - 2,8);
  UnsignedSaturate(uVar9 >> 8 & 0xff,8);
  UnsignedSaturate(uVar9 >> 0x10 & 0xff,8);
  UnsignedSaturate(uVar9 >> 0x18,8);
  uVar8 = uVar14 & 0xff;
  if ((uVar14 & 0xff) < uVar19) {
    uVar8 = uVar19;
  }
  uVar14 = (*pcVar6)(uVar15);
  uVar15 = (uint)*(byte *)((int)param_1 + 0xf);
  if (uVar15 < uVar8) {
LAB_00008a36:
    *(char *)((int)param_1 + 0xf) = (char)uVar8;
  }
  else if (uVar15 != 0) {
    uVar8 = uVar15 - 1;
    goto LAB_00008a36;
  }
  uVar8 = UnsignedSaturate((uVar14 & 0xff) - 2,8);
  UnsignedSaturate(uVar14 >> 8 & 0xff,8);
  UnsignedSaturate(uVar14 >> 0x10 & 0xff,8);
  UnsignedSaturate(uVar14 >> 0x18,8);
  uVar15 = uVar8 & 0xff;
  if ((uVar8 & 0xff) < uVar13) {
    uVar15 = uVar13;
  }
  uVar8 = (uint)(byte)param_1[4];
  if (uVar8 < uVar15) {
LAB_00008a54:
    *(char *)(param_1 + 4) = (char)uVar15;
  }
  else if (uVar8 != 0) {
    uVar15 = uVar8 - 1;
    goto LAB_00008a54;
  }
  uVar8 = (uint)*(byte *)((int)param_1 + 0x11);
  if (uVar8 < uVar19) {
LAB_00008a66:
    *(char *)((int)param_1 + 0x11) = (char)uVar19;
  }
  else if (uVar8 != 0) {
    uVar19 = uVar8 - 1;
    goto LAB_00008a66;
  }
  uVar8 = (uint)*(byte *)((int)param_1 + 0x12);
  if (uVar13 <= uVar8) {
    if (uVar8 == 0) goto LAB_00008a7c;
    uVar13 = uVar8 - 1;
  }
  *(char *)((int)param_1 + 0x12) = (char)uVar13;
LAB_00008a7c:
  FUN_0001d4c4(uVar9,(int)param_1 + 0x13,(int)param_1 + 0x15,*(undefined1 *)((int)param_1 + 0x17));
  FUN_0001d4c4(uVar14,param_1 + 5,(int)param_1 + 0x16,*(undefined1 *)((int)param_1 + 0x17));
  return;
}


