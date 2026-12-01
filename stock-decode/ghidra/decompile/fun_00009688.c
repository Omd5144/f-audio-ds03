/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00009688  entry: 0x00009688
 * Size: 490 bytes   Signature: undefined FUN_00009688(void)
 */

void FUN_00009688(undefined4 *param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 *puVar5;
  
  iVar1 = param_1[1];
  uVar2 = *(uint *)(iVar1 + 0x144) & *(uint *)(iVar1 + 0x148);
  *(uint *)(iVar1 + 0x144) = uVar2;
  if ((int)(uVar2 * 0x2000000) < 0) {
    FUN_00014d50(param_1);
  }
  if ((*(char *)(param_1 + 0x37) != '\0') && (-1 < *(int *)(iVar1 + 0x184) * 0x1000000)) {
    FUN_00018e44(s_usb_need_resume__0001c3af);
    *(undefined1 *)(param_1 + 0x37) = 0;
    iVar3 = param_1[2];
    iVar4 = param_1[3];
    *(uint *)(iVar1 + 0x184) = *(uint *)(iVar1 + 0x184) & 0xfeffffff;
    *(uint *)(iVar4 + 0x30) = *(uint *)(iVar4 + 0x30) & 0xbfffffff;
    *(uint *)(iVar3 + 0x800) = *(uint *)(iVar3 + 0x800) & 0xfffffbff;
    *(uint *)(iVar3 + 0x800) = *(uint *)(iVar3 + 0x800) & 0xdffcffff;
    *(uint *)(iVar4 + 0x30) = *(uint *)(iVar4 + 0x30) & 0xff1ffdff;
  }
  if ((uVar2 & 1) != 0) {
    FUN_00014de0(param_1);
  }
  if ((int)(uVar2 * 0x20000000) < 0) {
    FUN_00014cf0(param_1);
  }
  if ((((int)(uVar2 * 0x1000000) < 0) &&
      (iVar3 = param_1[0x2a], param_1[0x2a] = iVar3 + 1U, (uint)param_1[0x2b] <= iVar3 + 1U)) &&
     (param_1[0x2a] = 0, param_1[0x32] != 0)) {
    (*(code *)param_1[0x32])(*param_1);
  }
  if ((uVar2 & 0x100) != 0) {
    iVar3 = param_1[2];
    puVar5 = (undefined4 *)param_1[3];
    *(uint *)(iVar1 + 0x1a4) = *(uint *)(iVar1 + 0x1a4) | 0x7f0000;
    *puVar5 = 0xffffffff;
    do {
    } while (puVar5[0xc] * 4 < 0);
    *(uint *)(iVar1 + 0x144) = *(uint *)(iVar1 + 0x144) | 0x80;
    *(uint *)(iVar1 + 0x184) = *(uint *)(iVar1 + 0x184) | 0x800000;
    puVar5[0xc] = puVar5[0xc] | 0xe00200;
    *(uint *)(iVar3 + 0x800) = *(uint *)(iVar3 + 0x800) | 0x20030000;
    *(uint *)(iVar3 + 0x800) = *(uint *)(iVar3 + 0x800) | 0x400;
    *(uint *)(iVar1 + 0x184) = *(uint *)(iVar1 + 0x184) | 0x1000000;
    puVar5[0xc] = puVar5[0xc] | 0x40000000;
    *(undefined1 *)(param_1 + 0x37) = 1;
  }
  return;
}


