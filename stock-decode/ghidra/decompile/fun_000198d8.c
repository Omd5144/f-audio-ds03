/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000198d8  entry: 0x000198d8
 * Size: 218 bytes   Signature: undefined FUN_000198d8(void)
 */

void FUN_000198d8(int *param_1,undefined4 param_2,int param_3,int param_4)

{
  byte bVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  
  FUN_0001c99c();
  if (param_4 != 9) {
    iVar5 = *param_1;
    uVar6 = (uint)*(byte *)(param_1 + 1);
    bVar1 = (&DAT_000199b4)[param_4];
    uVar7 = (uint)bVar1;
    if ((param_4 == 1) && ((*(byte *)(DAT_000199c0 + 0x47) & 8) != 0)) {
      iVar4 = 0x12;
      puVar2 = (undefined1 *)(iVar5 + uVar7);
      do {
        *puVar2 = 0;
        iVar4 = iVar4 + -1;
        puVar2 = puVar2 + 1;
      } while (iVar4 != 0);
      *(byte *)(param_1 + 1) = bVar1;
      FUN_00000366(param_1,&DAT_0001dd20);
      uVar6 = (uint)*(byte *)(param_1 + 1);
    }
    puVar2 = (undefined1 *)(iVar5 + uVar6);
    puVar3 = puVar2 + 5;
    for (iVar4 = uVar6 - uVar7; puVar2 = puVar2 + -1, iVar4 != 0; iVar4 = iVar4 + -1) {
      *puVar3 = *puVar2;
      puVar3 = puVar3 + -1;
    }
    iVar4 = uVar6 + 6;
    puVar2 = (undefined1 *)(iVar5 + uVar7);
    *puVar2 = 0x7f;
    puVar2[1] = 0x41;
    puVar2[2] = 0x41;
    puVar2[3] = 0;
    puVar2[4] = 0;
    puVar2[5] = 0;
    if ((param_4 == 6) && (*(char *)(param_3 + 0x1a) != '\x03')) {
      *(char *)(param_1 + 1) = (char)iVar4;
      FUN_00000366(param_1,&DAT_0001dd3b);
      iVar4 = uVar6 + 0x12;
    }
    puVar2 = (undefined1 *)(iVar5 + iVar4);
    *puVar2 = 0x41;
    puVar2[1] = 0x41;
    puVar2[2] = 0x7f;
    puVar2[3] = 0;
    puVar2[4] = 0;
    puVar2[5] = 0;
    *(char *)(param_1 + 1) = (char)iVar4 + '\x06';
  }
  return;
}


