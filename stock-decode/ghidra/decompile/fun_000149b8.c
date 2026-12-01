/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000149b8  entry: 0x000149b8
 * Size: 820 bytes   Signature: undefined FUN_000149b8(void)
 */

void FUN_000149b8(undefined4 *param_1,byte param_2,byte param_3)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  uint uVar4;
  int iVar5;
  int local_1c;
  uint local_18;
  uint *local_14;
  
  bVar2 = param_3 + param_2 * '\x02';
  local_14 = (uint *)(param_1[bVar2 + 8] & 0xffffffe0);
  local_18 = 0;
  local_1c = 0;
  if ((((param_2 == 0) && (param_3 == 1)) &&
      ((*(uint *)(param_1[6] + (uint)bVar2 * 0x40 + 0x38) >> 1 & 1) != 0)) &&
     ((*(uint *)(param_1[6] + (uint)bVar2 * 0x40) >> 0x1d & 1) == 0)) {
    *(uint *)(param_1[6] + (uint)bVar2 * 0x40) =
         *(uint *)(param_1[6] + (uint)bVar2 * 0x40) | 0x20000000;
  }
  do {
    if (local_14 == (undefined4 *)0x0) {
      return;
    }
    bVar1 = false;
    uVar4 = param_1[bVar2 + 8];
    while (local_14 = (uint *)(uVar4 & 0xffffffe0), local_14 != (uint *)0x0) {
      if (((int)(local_14[1] * 0x1000000) < 0) || ((local_14[1] >> 0xf & 1) != 0)) {
        if ((-1 < (int)(local_14[1] * 0x1000000)) && ((local_14[1] >> 0xf & 1) != 0)) {
          bVar1 = true;
        }
        break;
      }
      uVar4 = *local_14;
    }
    if ((!bVar1) && (local_14 != (uint *)0x0)) {
      return;
    }
    local_14 = (uint *)(param_1[bVar2 + 8] & 0xffffffe0);
    while ((local_14 != (undefined4 *)0x0 && (-1 < (int)(local_14[1] * 0x1000000)))) {
      if (local_18 == 0) {
        local_18 = local_14[2] & 0xfffff000 | local_14[7] & 0xfff;
      }
      local_1c = local_1c +
                 (((local_14[7] & 0x7fffffff) >> 0xc) - ((local_14[1] & 0x7fffffff) >> 0x10));
      if (param_1[bVar2 + 8] == param_1[bVar2 + 0x18]) {
        param_1[bVar2 + 8] = 0;
        param_1[bVar2 + 0x18] = 0;
        *(undefined4 *)(param_1[6] + (uint)bVar2 * 0x40 + 8) = 1;
        *(undefined4 *)(param_1[6] + (uint)bVar2 * 0x40 + 0xc) = 0;
      }
      else {
        param_1[bVar2 + 8] = *(undefined4 *)param_1[bVar2 + 8];
      }
      if (((local_14[1] >> 0xf & 1) != 0) || ((uint)param_1[bVar2 + 8] >> 5 == 0)) {
        bVar3 = param_2 | param_3 << 7;
        if ((bVar3 == 0x80) && ((int)((uint)*(byte *)((int)param_1 + 0xd7) * 0x1000000) < 0)) {
          *(byte *)((int)param_1 + 0xd7) = *(byte *)((int)param_1 + 0xd7) & 0x7f;
          *(uint *)(param_1[1] + 0x154) =
               *(uint *)(param_1[1] + 0x154) & 0x1ffffff |
               (uint)*(byte *)((int)param_1 + 0xd7) << 0x19;
        }
        if (param_1[0x31] != 0) {
          (*(code *)param_1[0x31])(*param_1,bVar3,local_18,local_1c);
        }
        local_18 = 0;
        local_1c = 0;
      }
      local_14[1] = 0;
      *local_14 = param_1[7];
      param_1[7] = local_14;
      *(char *)((int)param_1 + 0xd5) = *(char *)((int)param_1 + 0xd5) + '\x01';
      local_14 = (uint *)(param_1[bVar2 + 8] & 0xffffffe0);
      if ((local_14 != (undefined4 *)0x0) && ((int)(local_14[1] * 0x1000000) < 0)) {
        uVar4 = 1 << ((uint)param_2 + (uint)param_3 * 0x10 & 0xff);
        iVar5 = param_1[1];
        *(uint *)(iVar5 + 0x1b0) = uVar4;
        if ((*(uint *)(iVar5 + 0x1b8) & uVar4) == 0) {
          do {
          } while ((*(uint *)(iVar5 + 0x1b0) & uVar4) != 0);
          if ((*(uint *)(iVar5 + 0x1b8) & uVar4) == 0) {
            *(uint **)(param_1[6] + (uint)bVar2 * 0x40 + 8) = local_14;
            *(undefined4 *)(param_1[6] + (uint)bVar2 * 0x40 + 0xc) = 0;
            *(uint *)(iVar5 + 0x1b0) = uVar4;
          }
        }
      }
    }
  } while( true );
}


