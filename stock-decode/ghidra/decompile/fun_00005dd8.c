/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00005dd8  entry: 0x00005dd8
 * Size: 406 bytes   Signature: undefined FUN_00005dd8(void)
 */

int FUN_00005dd8(int param_1,undefined4 *param_2,uint param_3)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint local_24;
  int local_20;
  uint local_14;
  undefined4 *local_10;
  
  iVar2 = ((*(uint *)(param_1 + 0xb8) & 0x3c) >> 2) + 1;
  bVar1 = false;
  local_14 = param_3;
  local_10 = param_2;
  do {
    local_20 = 0;
    if (local_14 == 0) {
      return 0;
    }
    if (local_14 < (uint)(iVar2 * 8)) {
      do {
        if (local_14 <= (*(uint *)(param_1 + 0xf0) & 0xff) * 8) goto LAB_00005e72;
        local_20 = FUN_00005890(param_1,*(undefined4 *)(param_1 + 0x14));
      } while (local_20 == 0);
      bVar1 = true;
    }
    else {
      do {
        if (*(int *)(param_1 + 0x14) * 0x4000000 < 0) goto LAB_00005e72;
        local_20 = FUN_00005890(param_1,*(int *)(param_1 + 0x14));
      } while (local_20 == 0);
      bVar1 = true;
    }
LAB_00005e72:
    if (bVar1) {
      return local_20;
    }
    iVar3 = FUN_00005890(param_1,*(undefined4 *)(param_1 + 0x14));
    if (iVar3 != 0) {
      return iVar3;
    }
    if (local_14 < (uint)(iVar2 * 8)) {
      for (local_24 = 0; local_24 < local_14 >> 2; local_24 = local_24 + 1) {
        *local_10 = *(undefined4 *)(param_1 + local_24 * 4 + 0x100);
        local_10 = local_10 + 1;
      }
      local_14 = local_14 + local_24 * -4;
      if (local_14 != 0) {
        uVar4 = *(uint *)(param_1 + local_24 * 4 + 0x100);
        for (local_24 = 0; local_24 < local_14; local_24 = local_24 + 1) {
          *(char *)local_10 = (char)(uVar4 >> ((local_24 & 0x1f) << 3));
          local_10 = (undefined4 *)((int)local_10 + 1);
        }
      }
      local_14 = 0;
    }
    else {
      for (local_24 = 0; local_24 < (uint)(iVar2 * 2); local_24 = local_24 + 1) {
        *local_10 = *(undefined4 *)(param_1 + local_24 * 4 + 0x100);
        local_10 = local_10 + 1;
      }
      local_14 = local_14 + iVar2 * -8;
    }
    *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | 0x20;
  } while( true );
}


