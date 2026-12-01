/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000063d0  entry: 0x000063d0
 * Size: 322 bytes   Signature: undefined FUN_000063d0(void)
 */

int FUN_000063d0(int param_1,byte *param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_18;
  byte *local_14;
  
  iVar1 = ((*(uint *)(param_1 + 0xbc) & 0x3c) >> 2) + 1;
  local_18 = param_3;
  local_14 = param_2;
  while( true ) {
    if (local_18 == 0) {
      return 0;
    }
    do {
    } while (-1 < *(int *)(param_1 + 0x14) * 0x2000000);
    iVar2 = FUN_00005890(param_1,*(int *)(param_1 + 0x14));
    if (iVar2 != 0) break;
    if (local_18 < (uint)(iVar1 * 8)) {
      for (local_28 = 0; local_28 < local_18 >> 2; local_28 = local_28 + 1) {
        *(undefined4 *)(param_1 + local_28 * 4 + 0x180) = *(undefined4 *)local_14;
        local_14 = local_14 + 4;
      }
      local_18 = local_18 + local_28 * -4;
      if (local_18 != 0) {
        local_2c = 0;
        for (local_30 = 0; local_30 < local_18; local_30 = local_30 + 1) {
          local_2c = local_2c | (uint)*local_14 << ((local_30 & 0x1f) << 3);
          local_14 = local_14 + 1;
        }
        *(uint *)(param_1 + local_28 * 4 + 0x180) = local_2c;
      }
      local_18 = 0;
    }
    else {
      for (local_28 = 0; local_28 < (uint)(iVar1 * 2); local_28 = local_28 + 1) {
        *(undefined4 *)(param_1 + local_28 * 4 + 0x180) = *(undefined4 *)local_14;
        local_14 = local_14 + 4;
      }
      local_18 = local_18 + iVar1 * -8;
    }
    *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | 0x40;
  }
  return iVar2;
}


