/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00012330  entry: 0x00012330
 * Size: 224 bytes   Signature: undefined FUN_00012330(void)
 */

void FUN_00012330(int param_1,char param_2,undefined4 param_3,int param_4)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0xe4);
  if (param_2 == *(char *)(*(int *)(param_1 + 0xe0) + 0x19)) {
    FUN_00015020(param_1,param_2,
                 *(undefined4 *)(param_1 + (uint)*(byte *)(param_1 + 0x171) * 4 + 0xf4),
                 *(undefined2 *)(param_1 + 0x16c));
    bVar1 = *(char *)(param_1 + 0x171) + 1;
    *(byte *)(param_1 + 0x171) = bVar1;
    if (0xf < bVar1) {
      *(undefined1 *)(param_1 + 0x171) = 0;
    }
    *(int *)(param_1 + 0x15c) = *(int *)(param_1 + 0x15c) + param_4;
    if (*(int *)(iVar2 + 0x28) != 0) {
      (**(code **)(iVar2 + 0x28))(*(undefined4 *)(param_1 + 0x134),param_3,param_4);
    }
  }
  else if (param_2 == *(char *)(*(int *)(param_1 + 0xe0) + 0x1a)) {
    FUN_00013270(param_1,param_2);
  }
  else if (((*(byte *)(*(int *)(param_1 + 0xe0) + 0x31) & 1) != 0) &&
          (param_2 == *(char *)(*(int *)(param_1 + 0xe0) + 0x18))) {
    FUN_0000e4a8(param_1);
  }
  return;
}


