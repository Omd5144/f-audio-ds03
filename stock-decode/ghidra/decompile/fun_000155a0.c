/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000155a0  entry: 0x000155a0
 * Size: 560 bytes   Signature: undefined FUN_000155a0(void)
 */

undefined1 FUN_000155a0(int param_1,ushort *param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint local_2c;
  uint local_28;
  ushort local_1e;
  undefined1 local_9;
  
  iVar5 = *(int *)(param_1 + 4);
  uVar6 = 1 << ((byte)param_2[1] & 0xf | ((byte)param_2[1] & 0x80) >> 3);
  local_1e = *param_2 & 0x7ff;
  bVar2 = (byte)param_2[1] & 0xf;
  bVar1 = -((char)param_2[1] >> 7);
  bVar3 = bVar1 | bVar2 << 1;
  bVar4 = *(byte *)((int)param_2 + 3) & 3;
  FUN_000145d8(param_1,(char)param_2[1]);
  if (((*(uint *)(iVar5 + 0x1b0) & uVar6) == 0) && ((*(uint *)(iVar5 + 0x1b8) & uVar6) == 0)) {
    if (bVar4 == 1) {
      if (0x400 < local_1e) {
        local_1e = 0x400;
      }
      *(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) =
           (*(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) & 0x3fffffff) + 0x40000000;
    }
    else {
      *(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) =
           *(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) & 0x3fffffff;
    }
    *(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) =
         *(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) & 0xf800ffff |
         (uint)local_1e << 0x10;
    iVar7 = *(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40;
    *(uint *)(iVar7 + 0x38) = *(uint *)(iVar7 + 0x38) & 0xfffffffd | ((byte)param_2[2] & 1) << 1;
    if (bVar2 == 0) {
      *(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) =
           *(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) | 0x20000000;
    }
    else {
      *(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) =
           *(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) & 0xdfffffff |
           (uint)((char)param_2[2] == '\0') << 0x1d;
    }
    if (bVar4 == 0) {
      *(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) =
           *(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) | 0x8000;
      if (bVar1 == 0) {
        local_28 = 0xc0;
      }
      else {
        local_28 = 0xc00000;
      }
      *(uint *)(iVar5 + 0x1c0) = *(uint *)(iVar5 + 0x1c0) | local_28;
    }
    else {
      *(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) =
           *(uint *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) & 0xffff7fff;
      if (bVar1 == 0) {
        local_2c = (uint)bVar4 << 2 | 0xc0;
      }
      else {
        local_2c = (uint)bVar4 << 0x12 | 0xc00000;
      }
      iVar5 = iVar5 + (uint)bVar2 * 4;
      *(uint *)(iVar5 + 0x1c0) = *(uint *)(iVar5 + 0x1c0) | local_2c;
    }
    iVar5 = *(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40;
    *(uint *)(iVar5 + 0x38) = *(uint *)(iVar5 + 0x38) | 1;
    *(uint *)(param_1 + 0xa0) = *(uint *)(param_1 + 0xa0) | uVar6;
    local_9 = 1;
  }
  else {
    local_9 = 0;
  }
  return local_9;
}


