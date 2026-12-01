/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d9e4  entry: 0x0001d9e4
 * Size: 162 bytes   Signature: undefined FUN_0001d9e4(void)
 */

void FUN_0001d9e4(int param_1,uint *param_2,undefined4 param_3)

{
  undefined1 uVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  char *pcVar5;
  char local_20 [12];
  
  pcVar5 = local_20;
  *(undefined1 *)(param_1 + 5) = 0;
  *(undefined1 *)(param_1 + 4) = 8;
  if (*(char *)((int)param_2 + 0xe) == '\0') {
    uVar3 = 0x50;
  }
  else {
    uVar3 = 0x44;
  }
  FUN_0001da90(param_1,uVar3,param_3);
  if (*(char *)((int)param_2 + 0xe) == '\0') {
    uVar3 = 0x43;
  }
  else {
    uVar3 = 0x53;
  }
  FUN_0001da90(param_1,uVar3,param_3);
  if (*(char *)((int)param_2 + 0xe) == '\0') {
    uVar3 = 0x4d;
  }
  else {
    uVar3 = 0x44;
  }
  FUN_0001da90(param_1,uVar3,param_3);
  *(undefined1 *)(param_1 + 4) = 0x34;
  if (*(char *)((int)param_2 + 0xe) == '\0') {
    if (*param_2 == 0) {
      return;
    }
    uVar4 = *param_2 % 1000;
    iVar2 = FUN_0001dc4c(local_20);
    if (uVar4 != 0) {
      local_20[iVar2] = '.';
      local_20[iVar2 + 1] = (char)(uVar4 / 100) + '0';
      iVar2 = iVar2 + 2;
    }
  }
  else {
    iVar2 = FUN_0001dc4c(local_20,(short)param_2[2]);
  }
  for (; iVar2 != 0; iVar2 = iVar2 + -1) {
    uVar1 = *pcVar5;
    pcVar5 = pcVar5 + 1;
    FUN_0001da90(param_1,uVar1,param_3);
  }
  return;
}


