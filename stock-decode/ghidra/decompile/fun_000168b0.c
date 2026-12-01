/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000168b0  entry: 0x000168b0
 * Size: 884 bytes   Signature: undefined FUN_000168b0(void)
 */

undefined4 FUN_000168b0(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = *(int *)(param_1 + 0xe8);
  if (iVar1 == 0x101) {
    if (*(int *)(param_1 + 0xf0) == 0x20) {
      if ((*(byte *)(param_1 + 0xec) & 3) != 0) {
        uVar2 = FUN_00015ad0(param_1);
        return uVar2;
      }
      *(int *)(param_1 + 0x104) = *(int *)(param_1 + 0xf4) << 2;
    }
    else if (*(int *)(param_1 + 0xf0) == 0x10) {
      if ((*(byte *)(param_1 + 0xec) & 1) != 0) {
        uVar2 = FUN_00015ad0(param_1);
        return uVar2;
      }
      *(int *)(param_1 + 0x104) = *(int *)(param_1 + 0xf4) << 1;
    }
    else {
      if (*(int *)(param_1 + 0xf0) != 8) {
        uVar2 = FUN_00015ad0(param_1);
        return uVar2;
      }
      *(undefined4 *)(param_1 + 0x104) = *(undefined4 *)(param_1 + 0xf4);
    }
    *(undefined4 *)(param_1 + 0xfc) = 3;
    *(undefined4 *)(param_1 + 0x100) = 0x56787856;
    return 0;
  }
  if (iVar1 == 0x202) {
    if (*(int *)(param_1 + 0xf0) == 0x20) {
      if ((*(byte *)(param_1 + 0xec) & 3) != 0) {
        uVar2 = FUN_00015ad0(param_1);
        return uVar2;
      }
      **(undefined4 **)(param_1 + 0xec) = *(undefined4 *)(param_1 + 0xf8);
    }
    else if (*(int *)(param_1 + 0xf0) == 0x10) {
      if ((*(byte *)(param_1 + 0xec) & 1) != 0) {
        uVar2 = FUN_00015ad0(param_1);
        return uVar2;
      }
      **(undefined2 **)(param_1 + 0xec) = (short)*(undefined4 *)(param_1 + 0xf8);
    }
    else {
      if (*(int *)(param_1 + 0xf0) != 8) {
        uVar2 = FUN_00015ad0(param_1);
        return uVar2;
      }
      **(undefined1 **)(param_1 + 0xec) = (char)*(undefined4 *)(param_1 + 0xf8);
    }
    *(undefined4 *)(param_1 + 0x104) = 0;
    *(undefined4 *)(param_1 + 0x10c) = 0;
    *(undefined4 *)(param_1 + 0xfc) = 3;
    *(undefined4 *)(param_1 + 0x100) = 0x56787856;
    return 0;
  }
  if (iVar1 == 0x404) {
LAB_00016b8e:
    *(undefined4 *)(param_1 + 0xfc) = 2;
    *(undefined4 *)(param_1 + 0x10c) = *(undefined4 *)(param_1 + 0xf4);
    *(undefined4 *)(param_1 + 0x114) = 0;
    *(undefined4 *)(param_1 + 0x118) = 0;
    return 0;
  }
  if (iVar1 != 0x505) {
    if (iVar1 == 0xa0a) goto LAB_00016b8e;
    if (iVar1 == 0xc0c) {
      *(undefined4 *)(param_1 + 0x100) = 0x56787856;
      *(undefined4 *)(param_1 + 0xfc) = 3;
      return 0xffffffff;
    }
    if (((((iVar1 != 0xa015) && (iVar1 != 0xa025)) && (iVar1 != 0xa115)) &&
        (((iVar1 != 0xa125 && (iVar1 != 0xa215)) &&
         ((iVar1 != 0xa225 && ((iVar1 != 0xa315 && (iVar1 != 0xa325)))))))) && (iVar1 != 0xa425)) {
      if (iVar1 == 0xa515) goto LAB_00016b8e;
      if ((iVar1 != 0xa525) && (iVar1 != 0xa615)) {
        if (iVar1 == 0xa625) goto LAB_00016b8e;
        if (((((iVar1 != 0xa715) && (iVar1 != 0xa725)) && (iVar1 != 0xa735)) &&
            ((iVar1 != 0xa815 && (iVar1 != 0xa915)))) && ((iVar1 != 0xaa15 && (iVar1 != 0xab15)))) {
          if (iVar1 == 0xaf15) {
            *(undefined4 *)(param_1 + 0xfc) = 2;
            *(undefined4 *)(param_1 + 0x10c) = *(undefined4 *)(param_1 + 0xf4);
            *(undefined4 *)(param_1 + 0x114) = 0;
            *(undefined4 *)(param_1 + 0x118) = 0;
            *(undefined4 *)(param_1 + 0x100) = 0x56787856;
            return 0;
          }
          return 0xffffffff;
        }
      }
    }
  }
  *(undefined4 *)(param_1 + 0xfc) = 3;
  *(undefined4 *)(param_1 + 0x100) = 0x56787856;
  return 0;
}


