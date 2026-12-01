/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000efa0  entry: 0x0000efa0
 * Size: 108 bytes   Signature: undefined FUN_0000efa0(void)
 */

void FUN_0000efa0(int param_1)

{
  int iVar1;
  
  if (param_1 != 0) {
    *(undefined1 *)(param_1 + 0xd6) = 3;
    *(undefined1 *)(param_1 + 0xd8) = 0;
    *(undefined1 *)(param_1 + 0xd7) = 0;
    *(undefined1 *)(param_1 + 0xdc) = 0;
  }
  iVar1 = *(int *)(param_1 + 4);
  *(uint *)(iVar1 + 0x140) = *(uint *)(iVar1 + 0x140) | 2;
  do {
  } while (*(int *)(iVar1 + 0x140) * 0x40000000 < 0);
  *(uint *)(iVar1 + 0x1a8) = *(uint *)(iVar1 + 0x1a8) & 0xfffffffc | 2;
  FUN_00014ed0(param_1);
  return;
}


