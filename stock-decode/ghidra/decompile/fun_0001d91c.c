/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d91c  entry: 0x0001d91c
 * Size: 200 bytes   Signature: undefined FUN_0001d91c(void)
 */

void FUN_0001d91c(int *param_1,undefined4 param_2,uint param_3,uint param_4)

{
  char cVar1;
  uint uVar2;
  byte bVar3;
  byte bVar4;
  uint uVar5;
  undefined4 unaff_r4;
  undefined4 unaff_r5;
  uint uVar6;
  undefined1 uVar7;
  undefined4 unaff_r7;
  undefined4 unaff_lr;
  
  FUN_0001d7b4();
  uVar6 = param_4;
  if (0x13 < param_4) {
    uVar6 = 0x14;
  }
  bVar4 = 10;
  bVar3 = 0;
  while( true ) {
    uVar2 = (uint)bVar3;
    *(byte *)(param_1 + 1) = bVar4;
    if (0x13 < uVar2) break;
    bVar3 = bVar3 + 1;
    uVar5 = 0;
    uVar7 = 0;
    if (bVar3 == uVar6) {
      uVar7 = 0x3c;
    }
    if (uVar2 < param_3) {
      uVar7 = 0x7e;
    }
    for (; uVar5 < 3; uVar5 = uVar5 + 1) {
      if (-1 < (char)bVar4) {
        *(undefined1 *)(*param_1 + (uint)bVar4) = uVar7;
        bVar4 = *(byte *)(param_1 + 1);
      }
      bVar4 = bVar4 + 1;
      *(byte *)(param_1 + 1) = bVar4;
    }
    if (-1 < (char)bVar4) {
      *(undefined1 *)(*param_1 + (uint)bVar4) = 0;
      bVar4 = *(byte *)(param_1 + 1);
    }
    bVar4 = bVar4 + 1;
  }
  if (param_3 == 0) {
    param_3 = 0xffffffc4;
  }
  else {
    param_3 = param_3 * 3;
    if (0x3b < param_3) {
      param_3 = 0x3c;
    }
    param_3 = param_3 - 0x3c;
  }
  cVar1 = '\x01';
  for (uVar6 = -param_3; 9 < uVar6; uVar6 = uVar6 / 10) {
    cVar1 = cVar1 + '\x01';
  }
  *(char *)(param_1 + 1) = (cVar1 - (char)((int)param_3 >> 0x1f)) * -6 + '~';
  if (0x7fffffff < param_3) {
    FUN_0001d7b4(param_1,0x2d,0x7e,param_4,unaff_r4,unaff_r5,unaff_r7,unaff_lr);
    param_3 = -param_3;
  }
  FUN_0001d81c(param_1,param_3);
  return;
}


