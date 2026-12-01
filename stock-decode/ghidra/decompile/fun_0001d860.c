/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d860  entry: 0x0001d860
 * Size: 166 bytes   Signature: undefined FUN_0001d860(void)
 */

void FUN_0001d860(int param_1,uint *param_2,int param_3)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar1 = DAT_0001d908;
  *(undefined1 *)(param_1 + 5) = 1;
  FUN_0001dc8e(1,uVar1);
  uVar1 = FUN_00008ae4((char)param_2[7]);
  uVar1 = FUN_0001dc94(uVar1,uVar1);
  FUN_0001dc8e(uVar1,DAT_0001d90c);
  if (*(char *)((int)param_2 + 0xe) == '\0') {
    FUN_0001dc8e(0,DAT_0001d918);
    if (*(char *)((int)param_2 + 10) != '\0') {
      FUN_0001dc94();
    }
    if (param_3 != 0) {
      FUN_0001d7b4(param_1,0x20);
      uVar2 = *param_2;
      if (uVar2 < 1000) {
        FUN_0001d81c(param_1,uVar2);
        return;
      }
      FUN_0001d81c(param_1,uVar2 / 1000);
      uVar2 = uVar2 % 1000;
      if (uVar2 != 0) {
        FUN_0001d7b4(param_1,0x2e);
        FUN_0001dc94(uVar2,uVar2 / 100);
      }
      FUN_0001d7b4(param_1,0x4b);
      return;
    }
  }
  else {
    uVar1 = FUN_0001dc8e(*(char *)((int)param_2 + 0xe),DAT_0001d910);
    FUN_0001dc94(uVar1,(short)param_2[2]);
    if (param_3 != 0) {
      FUN_00000366(param_1,DAT_0001d914);
      return;
    }
  }
  return;
}


