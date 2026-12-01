/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d2dc  entry: 0x0001d2dc
 * Size: 318 bytes   Signature: undefined FUN_0001d2dc(void)
 */

void FUN_0001d2dc(int param_1)

{
  undefined1 uVar1;
  code *pcVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  undefined1 uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  int unaff_r7;
  
  FUN_00000644();
  (*DAT_0001d41c)(0xc);
  piVar3 = DAT_0001d420;
  if (&DAT_00001f40 + DAT_0001d424 <= (undefined *)(*DAT_0001d420 + DAT_0001d424)) {
    param_1 = *DAT_0001d420;
  }
  uVar6 = FUN_00000d9c();
  uVar5 = DAT_0001d434;
  uVar4 = DAT_0001d430;
  iVar9 = 0x1c;
  uVar1 = *(undefined1 *)((int)piVar3 + 0x2a);
  uVar8 = 0;
  iVar7 = 0;
  while ((piVar3 = DAT_0001d42c, uVar8 < 2 && (iVar7 == 0))) {
    if (uVar8 != 0) {
      FUN_0000d608(param_1);
    }
    FUN_000008dc();
    pcVar2 = DAT_0001d41c;
    (*DAT_0001d41c)(4);
    unaff_r7 = FUN_0000aaa0(param_1);
    FUN_000030d0();
    (*pcVar2)(1);
    FUN_0000aba0(unaff_r7,param_1);
    (*pcVar2)(6);
    FUN_00000dc0();
    FUN_0000d6c0(unaff_r7,param_1,0);
    (*pcVar2)(2);
    FUN_00000814(0x10000);
    FUN_0000d290(param_1,uVar4,0x10000,uVar5);
    (*pcVar2)(iVar9);
    iVar9 = iVar9 + 8;
    uVar8 = uVar8 + 1;
    iVar7 = FUN_0001d438();
  }
  iVar9 = *DAT_0001d428;
  *DAT_0001d42c = param_1;
  piVar3[1] = unaff_r7;
  *(undefined1 *)((int)piVar3 + 0x3a) = uVar6;
  *(undefined1 *)((int)piVar3 + 0x43) = uVar1;
  if ((char)piVar3[0xf] != -1) {
    *(char *)(piVar3 + 0xf) = (char)piVar3[0xf] + '\x01';
  }
  if (iVar7 == 0) {
    FUN_00000644();
    *(undefined1 *)((int)piVar3 + 0x42) = 0;
    *(undefined1 *)((int)piVar3 + 0x41) = 1;
    *(undefined1 *)(piVar3 + 0x10) = 3;
    *(byte *)((int)piVar3 + 0x5b) = *(byte *)((int)piVar3 + 0x5b) | 2;
    return;
  }
  FUN_000006b4();
  *(undefined1 *)((int)piVar3 + 0x42) = 1;
  *(undefined1 *)((int)piVar3 + 0x41) = 0;
  *(undefined1 *)((int)piVar3 + 0x59) = 0;
  piVar3[0x17] = iVar9;
  *(undefined1 *)(piVar3 + 0x10) = 0;
  *(byte *)((int)piVar3 + 0x5b) = *(byte *)((int)piVar3 + 0x5b) & 0xfd;
  *(undefined1 *)((int)piVar3 + 0x4e) = 0;
  *(undefined1 *)((int)piVar3 + 0x4f) = 0;
  *(undefined1 *)(piVar3 + 0x14) = 0;
  *(undefined1 *)((int)piVar3 + 0x51) = 0;
  return;
}


