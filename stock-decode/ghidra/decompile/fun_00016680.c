/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00016680  entry: 0x00016680
 * Size: 384 bytes   Signature: undefined FUN_00016680(void)
 */

void FUN_00016680(int param_1)

{
  int local_28;
  undefined2 local_22;
  int local_20;
  uint local_1c;
  int local_18;
  int local_14;
  undefined4 local_10;
  int local_c;
  
  local_c = param_1;
  if (*(uint *)(param_1 + 0x104) < 0x401) {
    if (*(uint *)(param_1 + 0x104) < 0x40) {
      local_28 = *(int *)(param_1 + 0x104);
    }
    else {
      local_28 = 0x40;
    }
    local_14 = local_28;
    *(int *)(param_1 + 0x104) = *(int *)(param_1 + 0x104) - local_28;
    if (*(int *)(param_1 + 0xf0) == 0x20) {
      for (local_18 = 0; local_18 < local_14; local_18 = local_18 + 4) {
        local_1c = **(uint **)(local_c + 0xec);
        if (*(undefined1 **)(local_c + 0xec) == &DAT_400fc010) {
          local_1c = local_1c | 0xa5b60000;
        }
        FUN_00010e70(*(int *)(local_c + 0xe0) + local_18 * 4 + 1,&local_1c,4);
        *(int *)(local_c + 0xec) = *(int *)(local_c + 0xec) + 4;
      }
    }
    else if (*(int *)(param_1 + 0xf0) == 0x10) {
      for (local_20 = 0; local_20 < local_14; local_20 = local_20 + 2) {
        local_22 = **(undefined2 **)(local_c + 0xec);
        FUN_00010e70(*(int *)(local_c + 0xe0) + local_20 * 2 + 1,&local_22,2);
        *(int *)(local_c + 0xec) = *(int *)(local_c + 0xec) + 2;
      }
    }
    else {
      FUN_00010e70(*(int *)(param_1 + 0xe0) + 1,*(undefined4 *)(param_1 + 0xec),local_28);
      *(int *)(local_c + 0xec) = *(int *)(local_c + 0xec) + local_14;
    }
  }
  else {
    local_10 = 0x89232389;
    FUN_00010e70(*(int *)(param_1 + 0xe0) + 1,&local_10,4);
    *(undefined4 *)(local_c + 0x104) = 0;
  }
  FUN_00015020(local_c,0x81,*(undefined4 *)(local_c + 0xe0),0x41);
  if (*(int *)(local_c + 0x104) == 0) {
    *(undefined4 *)(local_c + 0xfc) = 0;
  }
  return;
}


