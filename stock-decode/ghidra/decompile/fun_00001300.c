/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00001300  entry: 0x00001300
 * Size: 110 bytes   Signature: undefined FUN_00001300(void)
 */

void FUN_00001300(int param_1)

{
  int iVar1;
  ushort uVar2;
  ushort uVar3;
  undefined1 uVar4;
  
  iVar1 = DAT_00001370;
  uVar2 = *(short *)(DAT_00001370 + 0x55) >> 7;
  uVar3 = 0;
  if ((short)uVar2 < 0) {
    uVar3 = uVar2;
  }
  uVar3 = uVar3 ^ 0xff80;
  if ((short)uVar2 < -0x80) {
    uVar3 = 0;
  }
  uVar4 = (char)uVar3;
  if (0x80 < (uVar3 & 0xff)) {
    FUN_00001230(param_1);
    uVar4 = 0x80;
  }
  FUN_000012dc(uVar4);
  FUN_00000604();
  *(undefined2 *)(param_1 + 0x13) = 0x100;
  *(undefined1 *)(param_1 + 0x12) = uVar4;
  *(undefined2 *)(param_1 + 0x10) = *(undefined2 *)(iVar1 + 0x55);
  return;
}


