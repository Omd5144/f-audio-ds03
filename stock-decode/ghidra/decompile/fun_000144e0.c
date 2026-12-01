/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000144e0  entry: 0x000144e0
 * Size: 244 bytes   Signature: undefined FUN_000144e0(void)
 */

void FUN_000144e0(int param_1,byte param_2,byte param_3)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  undefined4 *local_c;
  
  iVar1 = (uint)param_3 + (uint)param_2 * 2;
  uVar2 = *(uint *)(param_1 + iVar1 * 4 + 0x20);
  while (local_c = (undefined4 *)(uVar2 & 0xffffffe0), local_c != (undefined4 *)0x0) {
    iVar3 = param_1 + iVar1 * 4;
    if (*(int *)(iVar3 + 0x20) == *(int *)(iVar3 + 0x60)) {
      *(undefined4 *)(param_1 + iVar1 * 4 + 0x20) = 0;
      *(undefined4 *)(param_1 + iVar1 * 4 + 0x60) = 0;
      *(undefined4 *)(*(int *)(param_1 + 0x18) + iVar1 * 0x40 + 8) = 1;
      *(undefined4 *)(*(int *)(param_1 + 0x18) + iVar1 * 0x40 + 0xc) = 0;
    }
    else {
      *(undefined4 *)(param_1 + iVar1 * 4 + 0x20) = **(undefined4 **)(param_1 + iVar1 * 4 + 0x20);
    }
    local_c[1] = 0;
    *local_c = *(undefined4 *)(param_1 + 0x1c);
    *(undefined4 **)(param_1 + 0x1c) = local_c;
    *(char *)(param_1 + 0xd5) = *(char *)(param_1 + 0xd5) + '\x01';
    uVar2 = *(uint *)(param_1 + iVar1 * 4 + 0x20);
  }
  return;
}


