/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000112c  entry: 0x0000112c
 * Size: 198 bytes   Signature: undefined FUN_0000112c(void)
 */

void FUN_0000112c(undefined1 *param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  char *pcVar1;
  code *pcVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  undefined1 uVar6;
  undefined4 uStack_18;
  
  pcVar2 = DAT_000011f8;
  pcVar1 = DAT_000011f4;
  *(undefined4 *)(param_1 + 10) = 0;
  param_1[9] = 0;
  *(undefined4 *)(param_1 + 5) = 0;
  *(undefined4 *)(param_1 + 1) = 0;
  *(undefined2 *)(param_1 + 0x16) = 0;
  *(undefined4 *)(param_1 + 0x12) = 0xff;
  *(undefined4 *)(param_1 + 0xe) = 0;
  uStack_18 = param_4;
  if (-1 < *pcVar1) {
    *pcVar1 = -0x5e;
    (*pcVar2)(pcVar1);
  }
  uVar4 = (uint)(byte)pcVar1[0x43];
  if ((((uVar4 & 0xc0) != 0x80) || ((uVar4 & 3) == 3)) || (uVar4 = (uVar4 & 0xf) >> 2, 1 < uVar4)) {
    pcVar1[0x43] = -0x7c;
    (*pcVar2)(pcVar1 + 0x43);
    uVar4 = 1;
  }
  if ((pcVar1[3] & 0xe0U) == 0xc0) {
    bVar3 = pcVar1[3] & 0xf;
  }
  else {
    bVar3 = 0;
  }
  FUN_00000f74(bVar3);
  uVar6 = 1;
  if (uVar4 != 1) {
    if (uVar4 == 2) {
      uVar6 = (undefined1)(((byte)pcVar1[0x43] & 0x1f) >> 4);
    }
    else {
      uVar6 = 0;
    }
  }
  *param_1 = uVar6;
  iVar5 = FUN_000011fc((int)&uStack_18 + 3);
  if (iVar5 == 0) {
    FUN_00001230(param_1,100);
  }
  FUN_0000bd10();
  return;
}


