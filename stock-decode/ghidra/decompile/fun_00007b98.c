/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007b98  entry: 0x00007b98
 * Size: 704 bytes   Signature: undefined FUN_00007b98(void)
 */

void FUN_00007b98(int param_1,uint param_2,uint param_3)

{
  byte bVar1;
  byte bVar2;
  ulonglong uVar3;
  ulonglong uVar4;
  uint uVar5;
  uint uVar6;
  uint local_38;
  byte local_30;
  byte local_2d;
  uint local_24;
  byte local_1c;
  byte local_1a;
  byte local_19;
  byte local_18;
  byte local_17;
  
  bVar1 = (byte)((uint)*(undefined4 *)(param_1 + 0x28) >> 0x10) & 0xf;
  local_17 = 1;
  local_18 = 1;
  local_1a = 0;
  local_1c = 0;
  local_24 = 0xffffffff;
  uVar5 = *(uint *)(param_1 + 0x10);
  FUN_00007870(param_1);
  for (local_19 = 0; local_19 < 8; local_19 = local_19 + 1) {
    bVar2 = ((char)(((int)(((ulonglong)(param_2 * 10) / (ulonglong)(uint)local_17) /
                          (ulonglong)param_3) + 5U) / 10) - (char)((bVar1 + 2) / (uint)local_17)) -
            2;
    if ((uint)bVar2 <= 0x78 - (bVar1 + 2) / (uint)local_17) {
      local_38 = (uint)(((ulonglong)param_2 / (ulonglong)(uint)local_17) /
                       (ulonglong)((uint)bVar2 + (bVar1 + 2) / (uint)local_17 + 2));
      if (local_38 < param_3) {
        local_38 = param_3 - local_38;
      }
      else {
        local_38 = local_38 - param_3;
      }
      if (local_38 < local_24) {
        local_1a = local_19;
        local_18 = local_17;
        local_24 = local_38;
        local_1c = bVar2;
        if (local_38 == 0) break;
      }
    }
    local_17 = local_17 << 1;
  }
  for (local_2d = (byte)((uint)local_1c - (bVar1 + 2) / (uint)local_18 >> 1);
      uVar4 = ((ulonglong)(param_2 * 0x34) / (ulonglong)param_3) / (ulonglong)local_18,
      ((uint)local_1c - (int)(uVar4 / 100)) + 1 < (uint)local_2d; local_2d = local_2d - 1) {
  }
  uVar6 = (uint)local_18;
  uVar3 = (ulonglong)uVar6;
  if (local_18 + 2 < (uint)(((ulonglong)param_2 / (ulonglong)param_3) / 0x14)) {
    local_30 = (byte)((uint)*(undefined4 *)(param_1 + 0x28) >> 0x18) & 0xf;
    uVar6 = (uint)(((ulonglong)param_2 / (ulonglong)param_3) * 0xcccccccd >> 0x20);
    if ((uint)local_30 <
        ((int)(((ulonglong)param_2 / (ulonglong)param_3) / 0x14) - (uint)local_18) - 2) {
      local_30 = ((char)(((ulonglong)param_2 / (ulonglong)param_3) / 0x14) - local_18) - 2;
    }
    *(uint *)(param_1 + 0x28) = *(uint *)(param_1 + 0x28) & 0xf0ffffff | (local_30 & 0xf) << 0x18;
  }
  *(uint *)(param_1 + 0x48) =
       (uint)local_1c - (uint)local_2d & 0x3f | (local_2d & 0x3f) << 8 |
       ((byte)((char)((uint)(((ulonglong)param_2 / (ulonglong)param_3) / (ulonglong)local_18) >> 1)
              - 1) & 0x3f) << 0x10 |
       ((byte)((char)((uint)(((ulonglong)param_2 / (ulonglong)param_3) / uVar3) >> 2) - 1) & 0x3f)
       << 0x18;
  *(uint *)(param_1 + 0x24) = *(uint *)(param_1 + 0x24) & 0xfffffff8 | local_1a & 7;
  if ((uVar5 & 1) != 0) {
    FUN_00007870(param_1,1,uVar6,(int)(uVar4 * 0x51eb851f));
  }
  return;
}


