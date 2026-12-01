/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001cc5c  entry: 0x0001cc5c
 * Size: 56 bytes   Signature: undefined FUN_0001cc5c(void)
 */

void FUN_0001cc5c(uint *param_1)

{
  code *pcVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  
  pcVar1 = DAT_00008ae0;
  uVar6 = *param_1;
  if ((uVar6 == 0) || (*(char *)((int)param_1 + 0xe) != '\0')) {
    *(undefined1 *)((int)param_1 + 0xf) = 0;
    *(undefined1 *)(param_1 + 4) = 0;
    *(undefined1 *)((int)param_1 + 0x11) = 0;
    *(undefined1 *)((int)param_1 + 0x12) = 0;
    *(undefined4 *)((int)param_1 + 0x13) = 0;
    return;
  }
  uVar4 = *DAT_0001cc98 + 0x3578;
  uVar10 = 0;
  uVar2 = uVar6 / 0x3200;
  if (0xf < uVar2) {
    uVar2 = 0x10;
  }
  iVar11 = uVar2 * 0x3ff8;
  if (uVar6 < 0x3200) {
    iVar11 = 0x3ff8;
  }
  uVar7 = 0;
  uVar2 = 0;
  uVar6 = 0;
  for (iVar5 = 0x80; iVar5 != 0; iVar5 = iVar5 + -1) {
    uVar8 = *(uint *)((uVar4 & 0x3fff) + DAT_00008adc);
    uVar3 = uVar8;
    if ((int)uVar8 < 0) {
      uVar3 = -uVar8;
    }
    uVar9 = DAT_00008ad8;
    if (uVar8 != 0x80000000) {
      uVar9 = uVar3 >> 8;
    }
    if (uVar6 < uVar9) {
      uVar6 = uVar9;
    }
    uVar8 = *(uint *)((uVar4 & 0x3fff) + DAT_00008adc + 4);
    uVar3 = uVar8;
    if ((int)uVar8 < 0) {
      uVar3 = -uVar8;
    }
    uVar7 = uVar7 + uVar9;
    uVar4 = uVar4 + iVar11;
    uVar9 = DAT_00008ad8;
    if (uVar8 != 0x80000000) {
      uVar9 = uVar3 >> 8;
    }
    if (uVar2 < uVar9) {
      uVar2 = uVar9;
    }
    uVar10 = uVar10 + uVar9;
  }
  uVar7 = (*DAT_00008ae0)(uVar7 >> 7);
  uVar10 = (*pcVar1)(uVar10 >> 7);
  uVar3 = (*pcVar1)(uVar6);
  uVar6 = UnsignedSaturate((uVar3 & 0xff) - 2,8);
  UnsignedSaturate(uVar3 >> 8 & 0xff,8);
  UnsignedSaturate(uVar3 >> 0x10 & 0xff,8);
  UnsignedSaturate(uVar3 >> 0x18,8);
  uVar4 = uVar6 & 0xff;
  if ((uVar6 & 0xff) < uVar7) {
    uVar4 = uVar7;
  }
  uVar6 = (*pcVar1)(uVar2);
  uVar2 = (uint)*(byte *)((int)param_1 + 0xf);
  if (uVar2 < uVar4) {
LAB_00008a36:
    *(char *)((int)param_1 + 0xf) = (char)uVar4;
  }
  else if (uVar2 != 0) {
    uVar4 = uVar2 - 1;
    goto LAB_00008a36;
  }
  uVar2 = UnsignedSaturate((uVar6 & 0xff) - 2,8);
  UnsignedSaturate(uVar6 >> 8 & 0xff,8);
  UnsignedSaturate(uVar6 >> 0x10 & 0xff,8);
  UnsignedSaturate(uVar6 >> 0x18,8);
  uVar4 = uVar2 & 0xff;
  if ((uVar2 & 0xff) < uVar10) {
    uVar4 = uVar10;
  }
  uVar2 = (uint)(byte)param_1[4];
  if (uVar2 < uVar4) {
LAB_00008a54:
    *(char *)(param_1 + 4) = (char)uVar4;
  }
  else if (uVar2 != 0) {
    uVar4 = uVar2 - 1;
    goto LAB_00008a54;
  }
  uVar2 = (uint)*(byte *)((int)param_1 + 0x11);
  if (uVar2 < uVar7) {
LAB_00008a66:
    *(char *)((int)param_1 + 0x11) = (char)uVar7;
  }
  else if (uVar2 != 0) {
    uVar7 = uVar2 - 1;
    goto LAB_00008a66;
  }
  uVar2 = (uint)*(byte *)((int)param_1 + 0x12);
  if (uVar10 <= uVar2) {
    if (uVar2 == 0) goto LAB_00008a7c;
    uVar10 = uVar2 - 1;
  }
  *(char *)((int)param_1 + 0x12) = (char)uVar10;
LAB_00008a7c:
  FUN_0001d4c4(uVar3,(int)param_1 + 0x13,(int)param_1 + 0x15,*(undefined1 *)((int)param_1 + 0x17));
  FUN_0001d4c4(uVar6,param_1 + 5,(int)param_1 + 0x16,*(undefined1 *)((int)param_1 + 0x17));
  return;
}


