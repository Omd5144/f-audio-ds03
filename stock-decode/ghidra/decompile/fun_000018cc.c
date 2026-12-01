/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000018cc  entry: 0x000018cc
 * Size: 146 bytes   Signature: undefined FUN_000018cc(void)
 */

void FUN_000018cc(int param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  short *psVar1;
  byte bVar2;
  int iVar3;
  uint extraout_r1;
  uint uVar4;
  int iVar5;
  uint uVar6;
  uint extraout_r2;
  uint uVar7;
  uint unaff_r7;
  int extraout_r12;
  undefined8 uVar8;
  
  psVar1 = DAT_00001960;
  uVar8 = FUN_0001b7d6();
  uVar7 = (int)*psVar1 >> 7;
  if ((int)uVar7 < 0) {
    unaff_r7 = uVar7;
  }
  uVar4 = unaff_r7 & 0xff ^ 0x80;
  if ((int)uVar7 < -0x80) {
    uVar4 = 0;
  }
  uVar4 = (int)((ulonglong)uVar8 >> 0x20) + uVar4;
  iVar5 = (int)*psVar1 >> 7;
  iVar3 = (int)uVar8;
  if (iVar5 < 0) {
    iVar3 = iVar5;
  }
  bVar2 = (byte)iVar3 ^ 0x80;
  if (iVar5 < extraout_r12) {
    bVar2 = 0;
  }
  uVar7 = 0x80;
  if ((int)uVar4 < 0x80) {
    uVar7 = uVar4;
  }
  uVar6 = (uint)bVar2;
  if ((int)uVar4 < 0) {
    uVar7 = 0;
  }
  if (uVar6 != (uVar7 & 0xff)) {
    FUN_000013fc();
    uVar4 = extraout_r1;
    uVar6 = extraout_r2;
  }
  *(undefined2 *)(param_1 + 0x13) = 0x100;
  *(short *)(param_1 + 0x10) = *psVar1;
  if (param_3 == 0) {
    return;
  }
  FUN_00001434(param_1,uVar4,uVar6,param_4);
  return;
}


