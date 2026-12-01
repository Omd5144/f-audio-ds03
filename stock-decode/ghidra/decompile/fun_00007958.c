/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007958  entry: 0x00007958
 * Size: 446 bytes   Signature: undefined FUN_00007958(void)
 */

void FUN_00007958(int param_1,byte *param_2,undefined4 param_3)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint local_20;
  
  iVar1 = FUN_000073c0(param_1);
  FUN_00003f00((int)*(short *)(&DAT_0001b7a8 + iVar1 * 2));
  FUN_00007b18(param_1);
  *(uint *)(param_1 + 0x10) = (param_2[2] & 1) << 3 | (~(uint)param_2[1] & 1) << 2;
  *(uint *)(param_1 + 0x20) =
       *(uint *)(param_1 + 0x20) & 0xfffffff8 |
       param_2[0x16] & 1 | (param_2[0x18] & 1) << 1 | (param_2[0x17] & 1) << 2;
  *(uint *)(param_1 + 0x24) =
       *(uint *)(param_1 + 0x24) & 0xf8fffdff | (param_2[4] & 7) << 0x18 | (param_2[3] & 1) << 9;
  FUN_00007e58(param_1,0);
  local_20 = *(uint *)(param_1 + 0x28);
  if (param_2[0x14] != 0) {
    uVar2 = FUN_00007310(param_3,param_2[0x14],1,0xf,0);
    local_20 = local_20 & 0xf0ffffff | (uVar2 & 0xf) << 0x18;
  }
  if (param_2[0x15] != 0) {
    uVar2 = FUN_00007310(param_3,param_2[0x15],1,0xf,0);
    local_20 = local_20 & 0xfff0ffff | (uVar2 & 0xf) << 0x10;
  }
  *(uint *)(param_1 + 0x28) = local_20;
  FUN_00007b98(param_1,param_3,*(undefined4 *)(param_2 + 8));
  uVar2 = *(uint *)(param_1 + 0x24) & 7;
  if (*(int *)(param_2 + 0xc) != 0) {
    uVar3 = FUN_00007310(param_3,*(undefined4 *)(param_2 + 0xc),1,0xfff,uVar2);
    *(uint *)(param_1 + 0x28) = *(uint *)(param_1 + 0x28) & 0xfffff000 | uVar3 & 0xfff;
  }
  if (*(int *)(param_2 + 0x10) != 0) {
    uVar2 = FUN_00007310(param_3,*(uint *)(param_2 + 0x10) >> 8,1,0xfff,uVar2);
    *(uint *)(param_1 + 0x2c) = *(uint *)(param_1 + 0x2c) & 0xfff000ff | (uVar2 & 0xfff) << 8;
  }
  FUN_00007870(param_1,*param_2 & 1);
  return;
}


