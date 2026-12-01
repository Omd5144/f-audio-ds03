/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001b940  entry: 0x0001b940
 * Size: 92 bytes   Signature: undefined FUN_0001b940(void)
 */

void FUN_0001b940(uint param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  uint *puVar1;
  undefined2 uVar2;
  
  puVar1 = DAT_0001b99c;
  if (DAT_0001b9a0 < param_1) {
    *DAT_0001b99c = DAT_0001b9a4;
    *(undefined1 *)((int)puVar1 + 6) = 1;
    if (param_1 == DAT_0001b9a8) {
      uVar2 = 0x40;
    }
    else if (param_1 == DAT_0001b9ac) {
      uVar2 = 0x80;
    }
    else if (param_1 == DAT_0001b9b0) {
      uVar2 = 0x100;
    }
    else {
      uVar2 = 0x200;
    }
    *(undefined2 *)(puVar1 + 1) = uVar2;
  }
  else {
    *DAT_0001b99c = param_1;
    *(undefined2 *)(puVar1 + 1) = 0;
    *(undefined1 *)((int)puVar1 + 6) = 0;
  }
  puVar1[2] = DAT_0001b9b4;
  FUN_0000d290(param_1,param_2,param_3,param_4);
  return;
}


