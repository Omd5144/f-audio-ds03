/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000c3a8  entry: 0x0000c3a8
 * Size: 300 bytes   Signature: undefined FUN_0000c3a8(void)
 */

undefined1 FUN_0000c3a8(int param_1,undefined4 param_2)

{
  ushort uVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
  uint local_18;
  
  *(undefined4 *)(param_1 + (uint)*(byte *)(param_1 + 0x36) * 4 + 0x1c) = param_2;
  bVar2 = *(char *)(param_1 + 0x36) + 1;
  *(byte *)(param_1 + 0x36) = bVar2;
  if (3 < bVar2) {
    *(undefined1 *)(param_1 + 0x36) = 0;
    uVar3 = *(uint *)(param_1 + 0x1c) & 0xff0000ff;
    if (uVar3 != (*(uint *)(param_1 + 0x20) & 0xff0000ff)) {
      return 0;
    }
    uVar4 = *(uint *)(param_1 + 0x24) & 0xff0000ff;
    if (uVar4 != (*(uint *)(param_1 + 0x28) & 0xff0000ff)) {
      return 0;
    }
    if (((uVar3 != 0x5000000) || (uVar4 != 0xfa000000)) &&
       ((uVar3 != 0xfa000000 || (uVar4 != 0x5000000)))) {
      return 0;
    }
    uVar1 = *(ushort *)(param_1 + 0x30);
    *(uint *)(&DAT_20204a80 + (uint)uVar1 * 4) =
         (*(uint *)(param_1 + 0x24) & 0xffffff) >> 8 | *(int *)(param_1 + 0x1c) << 8;
    local_18 = uVar1 + 1;
    if (0x3fff < local_18) {
      local_18 = 0;
    }
    *(uint *)(&DAT_20204a80 + local_18 * 4) =
         (*(uint *)(param_1 + 0x28) & 0xffffff) >> 8 | *(int *)(param_1 + 0x20) << 8;
    local_18 = local_18 + 1;
    if (0x3fff < local_18) {
      local_18 = 0;
    }
    *(short *)(param_1 + 0x30) = (short)local_18;
  }
  return 1;
}


