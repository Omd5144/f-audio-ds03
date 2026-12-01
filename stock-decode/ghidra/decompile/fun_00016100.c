/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00016100  entry: 0x00016100
 * Size: 834 bytes   Signature: undefined FUN_00016100(void)
 */

void FUN_00016100(int param_1)

{
  int iVar1;
  uint uVar2;
  undefined4 uVar3;
  int local_3c;
  int local_38;
  int local_30;
  int local_2c;
  int local_28;
  int local_20;
  
  iVar1 = *(int *)(param_1 + 0xe8);
  if (iVar1 == 0xc0c) {
    *(undefined4 *)(param_1 + 0x108) = 0;
    *(undefined4 *)(param_1 + 0x120) = 100;
  }
  else if (iVar1 == 0xa015) {
    FUN_0000edf8();
  }
  else if (iVar1 == 0xa025) {
    FUN_0000edf8();
  }
  else if (iVar1 == 0xa315) {
    uVar2 = *(uint *)(param_1 + 0xec);
    *(uint *)(param_1 + 0xec) = *(uint *)(param_1 + 0xec) & 0x3fffffff;
    uVar3 = FUN_0000e000(uVar2 >> 0x1e,*(undefined4 *)(param_1 + 0xec));
    *(undefined4 *)(param_1 + 0x108) = uVar3;
  }
  else if (iVar1 == 0xa325) {
    uVar3 = FUN_0000de38(*(uint *)(param_1 + 0xec) >> 0x1e,*(uint *)(param_1 + 0xec) & 0xff,
                         *(undefined1 *)(param_1 + 0xf0));
    *(undefined4 *)(param_1 + 0x108) = uVar3;
  }
  else if (iVar1 == 0xa425) {
    FUN_0000de20(*(uint *)(param_1 + 0xec) >> 0x1e);
  }
  else if (iVar1 == 0xa515) {
    local_20 = *(int *)(param_1 + 0xf4);
    uVar2 = *(uint *)(param_1 + 0xec);
    *(uint *)(param_1 + 0xec) = *(uint *)(param_1 + 0xec) & 0x3fffffff;
    local_28 = *(int *)(param_1 + 0xec);
    local_2c = *(int *)(param_1 + 0xe4);
    for (; 0 < local_20; local_20 = local_20 + -0x100) {
      uVar3 = FUN_0000e100(uVar2 >> 0x1e,local_28,*(undefined4 *)(param_1 + 0xf0),local_2c);
      *(undefined4 *)(param_1 + 0x108) = uVar3;
      if (*(int *)(param_1 + 0x108) != 0) {
        return;
      }
      local_2c = local_2c + 0x100;
      local_28 = local_28 + 0x100;
    }
  }
  else if (iVar1 == 0xa525) {
    uVar3 = FUN_0000dc38(*(uint *)(param_1 + 0xec) >> 0x19,*(uint *)(param_1 + 0xec) & 0x3fffffff);
    *(undefined4 *)(param_1 + 0x108) = uVar3;
  }
  else if (iVar1 == 0xa615) {
    local_30 = *(int *)(param_1 + 0xf4);
    uVar2 = *(uint *)(param_1 + 0xec);
    *(uint *)(param_1 + 0xec) = *(uint *)(param_1 + 0xec) & 0x3fffffff;
    local_38 = *(int *)(param_1 + 0xec);
    local_3c = *(int *)(param_1 + 0xe4);
    for (; 0 < local_30; local_30 = local_30 + -0x100) {
      FUN_0000e208(uVar2 >> 0x1e,local_38,*(undefined4 *)(param_1 + 0xf0),local_3c);
      local_3c = local_3c + 0x100;
      local_38 = local_38 + 0x100;
    }
    *(undefined4 *)(param_1 + 0x118) = 0;
    *(undefined4 *)(param_1 + 0x110) = *(undefined4 *)(param_1 + 0xf4);
  }
  else if (iVar1 == 0xa625) {
    uVar3 = FUN_0000df58(*(uint *)(param_1 + 0xec) >> 0x1e,*(uint *)(param_1 + 0xec) & 0x3fffffff,
                         *(undefined4 *)(param_1 + 0xf0),*(undefined4 *)(param_1 + 0xe4),
                         *(undefined4 *)(param_1 + 0xf4));
    *(undefined4 *)(param_1 + 0x108) = uVar3;
  }
  else if (iVar1 == 0xa725) {
    uVar3 = FUN_0000ddc0(*(uint *)(param_1 + 0xec) >> 0x19,*(uint *)(param_1 + 0xec) & 0x3fffffff,
                         *(undefined4 *)(param_1 + 0xf0),*(undefined4 *)(param_1 + 0xe4),
                         *(undefined4 *)(param_1 + 0xf4));
    *(undefined4 *)(param_1 + 0x108) = uVar3;
    *(undefined4 *)(param_1 + 0x118) = 0;
    *(undefined4 *)(param_1 + 0x110) = *(undefined4 *)(param_1 + 0xf4);
  }
  else if (iVar1 == 0xa735) {
    FUN_00008b90((int)*(char *)(param_1 + 0xec),*(undefined4 *)(param_1 + 0xf8));
  }
  else if (iVar1 == 0xa815) {
    uVar3 = FUN_0000dfb8(*(uint *)(param_1 + 0xec) >> 0x1e);
    *(undefined4 *)(param_1 + 0x108) = uVar3;
  }
  else if (iVar1 == 0xa915) {
    uVar3 = FUN_0000dab0(*(uint *)(param_1 + 0xec) >> 0x1e,*(undefined1 *)(param_1 + 0xec));
    *(undefined4 *)(param_1 + 0x108) = uVar3;
  }
  else if (iVar1 == 0xab15) {
    uVar3 = FUN_0000db68(*(uint *)(param_1 + 0xec) >> 0x1e,*(uint *)(param_1 + 0xec) & 0xff,
                         (*(uint *)(param_1 + 0xec) & 0xffff) >> 8);
    *(undefined4 *)(param_1 + 0x108) = uVar3;
  }
  else if (iVar1 == 0xaf15) {
    uVar3 = FUN_0000cab8(param_1 + 0x124);
    *(undefined4 *)(param_1 + 0x108) = uVar3;
  }
  return;
}


