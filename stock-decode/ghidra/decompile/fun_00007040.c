/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007040  entry: 0x00007040
 * Size: 392 bytes   Signature: undefined FUN_00007040(void)
 */

void FUN_00007040(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  byte local_18;
  byte local_17;
  byte local_16;
  byte local_15;
  uint local_c;
  
  for (local_c = 0; local_c < 4; local_c = local_c + 1) {
    *(undefined1 *)(param_1 + local_c * 4) = *(undefined1 *)(param_2 + local_c * 4);
    iVar3 = local_c * 4 + 1;
    *(undefined1 *)(param_1 + iVar3) = *(undefined1 *)(param_2 + iVar3);
    iVar3 = local_c * 4 + 2;
    *(undefined1 *)(param_1 + iVar3) = *(undefined1 *)(param_2 + iVar3);
    iVar3 = local_c * 4 + 3;
    *(undefined1 *)(param_1 + iVar3) = *(undefined1 *)(param_2 + iVar3);
  }
  for (local_c = 4; local_c < 0x2c; local_c = local_c + 1) {
    iVar3 = local_c * 4 + -4;
    local_18 = *(byte *)(param_1 + iVar3);
    local_17 = *(byte *)(iVar3 + param_1 + 1);
    local_16 = *(byte *)(iVar3 + param_1 + 2);
    local_15 = *(byte *)(iVar3 + param_1 + 3);
    if ((local_c & 3) == 0) {
      uVar2 = (uint)local_17;
      local_17 = (&DAT_0001bb12)[local_16];
      local_16 = (&DAT_0001bb12)[local_15];
      local_15 = (&DAT_0001bb12)[local_18];
      local_18 = (&DAT_0001bb12)[uVar2] ^ *(byte *)((local_c >> 2) + 0x1b4f4);
    }
    iVar3 = local_c * 4;
    iVar1 = local_c * 4 + -0x10;
    *(byte *)(param_1 + iVar3) = *(byte *)(param_1 + iVar1) ^ local_18;
    *(byte *)(iVar3 + param_1 + 1) = *(byte *)(iVar1 + param_1 + 1) ^ local_17;
    *(byte *)(iVar3 + param_1 + 2) = *(byte *)(iVar1 + param_1 + 2) ^ local_16;
    *(byte *)(iVar3 + param_1 + 3) = *(byte *)(iVar1 + param_1 + 3) ^ local_15;
  }
  return;
}


