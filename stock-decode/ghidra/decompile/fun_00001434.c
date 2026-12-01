/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00001434  entry: 0x00001434
 * Size: 66 bytes   Signature: undefined FUN_00001434(void)
 */

void FUN_00001434(int param_1)

{
  short *psVar1;
  short sVar2;
  short sVar3;
  byte bVar4;
  
  psVar1 = DAT_00001478;
  sVar2 = *DAT_00001478 >> 7;
  sVar3 = 0;
  if (sVar2 < 0) {
    sVar3 = sVar2;
  }
  bVar4 = (byte)sVar3 ^ 0x80;
  if (sVar2 < -0x80) {
    bVar4 = 0;
  }
  if (bVar4 != *(byte *)(param_1 + 0x12)) {
    FUN_00001230(param_1);
    *(byte *)(param_1 + 0x12) = bVar4;
  }
  *(undefined2 *)(param_1 + 0x13) = 0x100;
  *(short *)(param_1 + 0x10) = *psVar1;
  return;
}


