/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d81c  entry: 0x0001d81c
 * Size: 66 bytes   Signature: undefined FUN_0001d81c(void)
 */

void FUN_0001d81c(undefined4 param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  undefined1 extraout_r1;
  int iVar2;
  int extraout_r2;
  uint uVar3;
  uint extraout_r3;
  uint uVar4;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  uStack_18 = param_4;
  uStack_1c = param_3;
  uStack_20 = param_2;
  if (param_2 == 0) {
    FUN_0001d7b4(param_1,0x30);
    return;
  }
  uVar1 = 0;
  uVar3 = 10;
  iVar2 = (int)&uStack_20 + 2;
  while (uVar4 = uVar1 & 0xff, param_2 != 0) {
    uVar1 = FUN_0001dc9a(uVar1 + 1);
    *(undefined1 *)(extraout_r2 + uVar4) = extraout_r1;
    param_2 = param_2 / uVar3;
    iVar2 = extraout_r2;
    uVar3 = extraout_r3;
  }
  for (; uVar4 != 0; uVar4 = uVar4 - 1) {
    FUN_0001d7b4(param_1,*(undefined1 *)(iVar2 + -1 + uVar4));
  }
  return;
}


