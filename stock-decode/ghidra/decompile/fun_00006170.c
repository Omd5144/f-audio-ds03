/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00006170  entry: 0x00006170
 * Size: 278 bytes   Signature: undefined FUN_00006170(void)
 */

undefined4 FUN_00006170(int param_1,undefined4 *param_2)

{
  int iVar1;
  undefined4 local_18;
  uint local_14;
  
  local_14 = 0;
  local_18 = 0;
  iVar1 = param_1 + (uint)*(byte *)(param_2 + 1) * 4;
  *(uint *)(iVar1 + 0x80) = *(uint *)(iVar1 + 0x80) | 0x80000000;
  *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) | 0x1e;
  *(undefined4 *)(param_1 + 0xa0) = *param_2;
  *(uint *)(param_1 + 0xbc) = *(uint *)(param_1 + 0xbc) | 1;
  *(uint *)(param_1 + 0xb8) = *(uint *)(param_1 + 0xb8) | 1;
  if (((*(char *)((int)param_2 + 5) == '\x02') || (*(char *)((int)param_2 + 5) == '\x03')) ||
     (*(char *)((int)param_2 + 5) == '\x01')) {
    local_14 = (uint)*(ushort *)(param_2 + 3);
  }
  *(uint *)(param_1 + 0xa4) =
       local_14 |
       (uint)*(byte *)((int)param_2 + 7) * 0x1000000 - 0x1000000 & 0x7000000 |
       (*(byte *)((int)param_2 + 6) & 0xf) << 0x10;
  *(uint *)(param_1 + 0xb0) = *(uint *)(param_1 + 0xb0) | 1;
  if ((*(char *)((int)param_2 + 5) == '\x03') || (*(char *)((int)param_2 + 5) == '\x01')) {
    local_18 = FUN_000063d0(param_1,param_2[2],param_2[3]);
  }
  else if (*(char *)((int)param_2 + 5) == '\x02') {
    local_18 = FUN_00005dd8(param_1,param_2[2],param_2[3]);
  }
  do {
    iVar1 = FUN_00005970(param_1);
  } while (iVar1 == 0);
  if (*(char *)((int)param_2 + 5) == '\0') {
    local_18 = FUN_00005890(param_1,*(undefined4 *)(param_1 + 0x14));
  }
  return local_18;
}


