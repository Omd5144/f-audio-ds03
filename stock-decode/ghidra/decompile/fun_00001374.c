/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00001374  entry: 0x00001374
 * Size: 124 bytes   Signature: undefined FUN_00001374(void)
 */

void FUN_00001374(int param_1,int param_2)

{
  short sVar1;
  char cVar2;
  uint uVar3;
  uint uVar4;
  
  sVar1 = *(short *)(param_2 + 4);
  uVar4 = (int)sVar1 >> 7;
  uVar3 = 0;
  if ((int)uVar4 < 0) {
    uVar3 = uVar4;
  }
  if (-0x81 < (int)uVar4) {
    uVar3 = (uVar3 ^ 0xffffff80) & 0xff;
  }
  if (*(char *)(param_1 + 0x14) == '\0') {
    *(undefined2 *)(param_1 + 0x12) = 0x3ff;
    *(short *)(param_1 + 0x10) = sVar1;
    *(undefined1 *)(param_1 + 0x14) = 1;
    return;
  }
  if (sVar1 != *(short *)(param_1 + 0x10)) {
    *(undefined1 *)(param_1 + 0x13) = 1;
    *(short *)(param_1 + 0x10) = sVar1;
    return;
  }
  if ((*(char *)(param_1 + 0x13) == '\0') ||
     (cVar2 = *(char *)(param_1 + 0x13) + -1, *(char *)(param_1 + 0x13) = cVar2, cVar2 != '\0')) {
    return;
  }
  FUN_00001434(param_1,sVar1,uVar3);
  return;
}


