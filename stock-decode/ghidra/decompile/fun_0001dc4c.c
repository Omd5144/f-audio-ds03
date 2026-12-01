/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001dc4c  entry: 0x0001dc4c
 * Size: 66 bytes   Signature: undefined FUN_0001dc4c(void)
 */

uint FUN_0001dc4c(undefined1 *param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  undefined1 *puVar1;
  undefined1 extraout_r1;
  uint uVar2;
  int extraout_r2;
  uint uVar3;
  uint extraout_r3;
  int iVar4;
  undefined4 local_20;
  undefined4 uStack_1c;
  undefined4 uStack_18;
  
  if (param_2 == 0) {
    *param_1 = 0x30;
    uVar2 = 1;
  }
  else {
    uStack_18 = param_4;
    uStack_1c = param_3;
    uVar3 = 0;
    local_20 = param_2;
    for (; param_2 != 0; param_2 = param_2 / 10) {
      param_1 = (undefined1 *)FUN_0001dc9a();
      *(undefined1 *)((int)&local_20 + extraout_r2 + 2) = extraout_r1;
      uVar3 = extraout_r3;
    }
    iVar4 = (int)&local_20 + 1;
    for (uVar2 = 0; (uVar3 & 0xff) != uVar2; uVar2 = uVar2 + 1) {
      puVar1 = (undefined1 *)(iVar4 + (uVar3 & 0xff));
      iVar4 = iVar4 + -1;
      param_1[uVar2] = *puVar1;
    }
  }
  return uVar2 & 0xff;
}


