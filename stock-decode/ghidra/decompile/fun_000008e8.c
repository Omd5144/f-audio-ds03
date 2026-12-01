/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000008e8  entry: 0x000008e8
 * Size: 314 bytes   Signature: undefined FUN_000008e8(void)
 */

byte FUN_000008e8(int param_1,int param_2)

{
  char cVar1;
  bool bVar2;
  int *piVar3;
  byte bVar4;
  undefined4 uVar5;
  int iVar6;
  char cVar7;
  
  piVar3 = DAT_0000097c;
  if ((*(char *)((int)DAT_0000097c + 0x42) == '\0') && (iVar6 = FUN_00000720(), iVar6 == 0)) {
    bVar2 = false;
  }
  else {
    bVar2 = true;
    *(undefined1 *)(piVar3 + 0x14) = 1;
  }
  *(undefined1 *)((int)piVar3 + 0x4e) = 1;
  *(char *)((int)piVar3 + 0x4f) = (char)piVar3[0x14];
  *(undefined1 *)((int)piVar3 + 0x51) = 0;
  *(undefined1 *)((int)piVar3 + 0x41) = 0;
  piVar3[6] = DAT_00000980 + param_1;
  piVar3[7] = DAT_00000984 + param_1;
  if (param_2 != 0) {
    FUN_00000644();
    if (*piVar3 != 0) {
      FUN_0000d608(*piVar3);
    }
    FUN_000008dc();
    *(undefined1 *)((int)piVar3 + 0x42) = 0;
    *(undefined1 *)(piVar3 + 0x11) = 0;
    bVar4 = *(byte *)((int)piVar3 + 0x5b) | 1;
    *(byte *)((int)piVar3 + 0x5b) = bVar4;
    return bVar4;
  }
  if (*(char *)((int)piVar3 + 0x42) == '\0') {
    if (bVar2) {
      FUN_00000644();
      iVar6 = DAT_00000988;
      piVar3[2] = param_1;
      piVar3[3] = iVar6 + param_1;
      *(undefined1 *)(piVar3 + 0x11) = 1;
    }
    return bVar2;
  }
  FUN_000007fc();
  piVar3 = DAT_000007ec;
  cVar1 = *(char *)((int)DAT_000007ec + 0x3a);
  if (cVar1 == '\0') {
    return false;
  }
  cVar7 = '\x01';
  iVar6 = *DAT_000007f0;
  *(undefined1 *)((int)DAT_000007ec + 0x33) = 1;
  if (piVar3[2] != 0) {
    if (DAT_000007f4 < (uint)(iVar6 - piVar3[2])) {
      cVar7 = '\x01';
    }
    else {
      if (*(char *)((int)piVar3 + 0x3d) == -1) goto LAB_00000782;
      cVar7 = *(char *)((int)piVar3 + 0x3d) + '\x01';
    }
  }
  *(char *)((int)piVar3 + 0x3d) = cVar7;
LAB_00000782:
  *(bool *)((int)piVar3 + 0x3e) = 1 < *(byte *)((int)piVar3 + 0x3d);
  piVar3[2] = iVar6;
  *(undefined1 *)((int)piVar3 + 0x3a) = 0;
  *(undefined1 *)((int)piVar3 + 0x39) = 0;
  *piVar3 = iVar6;
  piVar3[1] = iVar6 + DAT_000007f8;
  *(undefined1 *)(piVar3 + 0xf) = 1;
  *(byte *)((int)piVar3 + 0x53) = *(byte *)((int)piVar3 + 0x53) & 0xfe;
  if (*(short *)((int)piVar3 + 0x1a) != -1) {
    *(short *)((int)piVar3 + 0x1a) = *(short *)((int)piVar3 + 0x1a) + 1;
  }
  FUN_00000644();
  uVar5 = 0x2000;
  if (*(char *)((int)piVar3 + 0x3e) == '\0') {
    uVar5 = 0x1000;
  }
  FUN_00000814(uVar5);
  *(undefined1 *)((int)piVar3 + 0x33) = 0;
  return cVar1;
}


