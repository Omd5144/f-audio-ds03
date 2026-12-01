/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000145d8  entry: 0x000145d8
 * Size: 460 bytes   Signature: undefined FUN_000145d8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_000145d8(int param_1,byte param_2)

{
  bool bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint *local_24;
  
  iVar3 = *(int *)(param_1 + 4);
  uVar4 = 1 << (param_2 & 0xf | (param_2 & 0x80) >> 3);
  bVar2 = (param_2 & 0xf) << 1 | param_2 >> 7;
  uVar5 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar5 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  uVar6 = *(uint *)(param_1 + (uint)bVar2 * 4 + 0x20);
  while (local_24 = (uint *)(uVar6 & 0xffffffe0), local_24 != (uint *)0x0) {
    local_24[7] = local_24[7] | 0x80000000;
    uVar6 = *local_24;
  }
  uVar6 = *(uint *)(param_1 + (uint)bVar2 * 4 + 0x20);
  do {
    local_24 = (uint *)(uVar6 & 0xffffffe0);
    if ((local_24 == (undefined4 *)0x0) || (-1 < (int)local_24[7])) {
      if (local_24 == (undefined4 *)0x0) {
        *(undefined4 *)(*(int *)(param_1 + 0x18) + (uint)bVar2 * 0x40 + 8) = 1;
        *(undefined4 *)(*(int *)(param_1 + 0x18) + (uint)bVar2 * 0x40 + 0xc) = 0;
      }
      bVar1 = (bool)isCurrentModePrivileged();
      if (bVar1) {
        enableIRQinterrupts((uVar5 & 1) == 1);
      }
      return uVar5;
    }
    if ((int)(local_24[1] * 0x1000000) < 0) {
      do {
        *(uint *)(iVar3 + 0x1b4) = *(uint *)(iVar3 + 0x1b4) | uVar4;
        do {
          if ((*(uint *)(iVar3 + 0x1b4) & uVar4) == 0) break;
        } while (_DAT_400d81c0 * 0x10000000 < 0);
      } while ((*(uint *)(iVar3 + 0x1b8) & uVar4) != 0);
    }
    iVar7 = param_1 + (uint)bVar2 * 4;
    if (*(int *)(iVar7 + 0x20) == *(int *)(iVar7 + 0x60)) {
      *(undefined4 *)(param_1 + (uint)bVar2 * 4 + 0x20) = 0;
      *(undefined4 *)(param_1 + (uint)bVar2 * 4 + 0x60) = 0;
    }
    else {
      *(undefined4 *)(param_1 + (uint)bVar2 * 4 + 0x20) =
           **(undefined4 **)(param_1 + (uint)bVar2 * 4 + 0x20);
    }
    local_24[1] = 0;
    *local_24 = *(undefined4 *)(param_1 + 0x1c);
    *(uint **)(param_1 + 0x1c) = local_24;
    *(char *)(param_1 + 0xd5) = *(char *)(param_1 + 0xd5) + '\x01';
    uVar6 = *(uint *)(param_1 + (uint)bVar2 * 4 + 0x20);
  } while( true );
}


