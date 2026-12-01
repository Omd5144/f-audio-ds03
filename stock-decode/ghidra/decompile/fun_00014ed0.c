/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00014ed0  entry: 0x00014ed0
 * Size: 336 bytes   Signature: undefined FUN_00014ed0(void)
 */

void FUN_00014ed0(int param_1)

{
  int iVar1;
  int iVar2;
  int local_14;
  uint local_10;
  int *local_c;
  
  iVar1 = *(int *)(param_1 + 4);
  if (param_1 != 0) {
    *(undefined4 *)(param_1 + 0x1c) = *(undefined4 *)(param_1 + 0x14);
    local_c = *(int **)(param_1 + 0x1c);
    for (local_10 = 1; local_10 < (uint)(int)*(char *)(param_1 + 0xd4); local_10 = local_10 + 1) {
      *local_c = *(int *)(param_1 + 0x14) + local_10 * 0x20;
      local_c = (int *)*local_c;
    }
    *local_c = 0;
    *(undefined1 *)(param_1 + 0xd5) = *(undefined1 *)(param_1 + 0xd4);
  }
  *(uint *)(iVar1 + 0x140) = *(uint *)(iVar1 + 0x140) & 0xff00ffff;
  *(undefined4 *)(iVar1 + 0x140) = *(undefined4 *)(iVar1 + 0x140);
  *(uint *)(iVar1 + 0x1a8) = *(uint *)(iVar1 + 0x1a8) | 8;
  *(uint *)(iVar1 + 0x1a8) = *(uint *)(iVar1 + 0x1a8) & 0xfffffffb;
  if (param_1 == 0) {
    *(undefined4 *)(iVar1 + 0x158) = 0;
  }
  else {
    *(undefined4 *)(param_1 + 0xa4) = 0;
    *(undefined4 *)(param_1 + 0xa0) = 0;
    *(undefined1 *)(param_1 + 0xdb) = 0;
    for (local_14 = 0; local_14 < 0x10; local_14 = local_14 + 1) {
      *(undefined4 *)(*(int *)(param_1 + 0x18) + local_14 * 0x40 + 8) = 1;
      *(uint *)(*(int *)(param_1 + 0x18) + local_14 * 0x40) =
           *(uint *)(*(int *)(param_1 + 0x18) + local_14 * 0x40) & 0xf800ffff | 0x400000;
      iVar2 = *(int *)(param_1 + 0x18) + local_14 * 0x40;
      *(uint *)(iVar2 + 0x38) = *(uint *)(iVar2 + 0x38) & 0xfffffffe;
      *(undefined4 *)(param_1 + local_14 * 4 + 0x20) = 0;
      *(undefined4 *)(param_1 + local_14 * 4 + 0x60) = 0;
    }
    *(undefined4 *)(iVar1 + 0x158) = *(undefined4 *)(param_1 + 0x18);
  }
  *(undefined4 *)(iVar1 + 0x154) = 0;
  *(undefined4 *)(iVar1 + 0x148) = 0x147;
  if (param_1 != 0) {
    *(undefined1 *)(param_1 + 0xd8) = 0;
    *(undefined1 *)(param_1 + 0xd9) = 0;
  }
  return;
}


