/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: SysTick_Handler  entry: 0x00018570
 * Size: 256 bytes   Signature: undefined SysTick_Handler(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void SysTick_Handler(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  bool bVar8;
  
  _DAT_200000b4 = _DAT_200000b4 + 1;
  uVar7 = 0;
  bVar8 = (bool)isCurrentModePrivileged();
  if (bVar8) {
    uVar7 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  iVar5 = _DAT_20000064;
  do {
    if (iVar5 == 0) break;
    iVar6 = *(int *)(iVar5 + 0x20);
    if (0 < *(int *)(iVar5 + 0x18)) {
      if (*(int *)(iVar5 + 0x18) == 1) {
        FUN_00017ea8(iVar5,1);
        *(undefined4 *)(iVar5 + 0x1c) = 0x2000;
      }
      *(int *)(iVar5 + 0x18) = *(int *)(iVar5 + 0x18) + -1;
    }
    bVar8 = iVar5 != iVar6;
    iVar5 = iVar6;
  } while (bVar8);
  if ((_DAT_200000b4 & 0x3ff) == 0) {
    FUN_00017400();
  }
  FUN_000108d0();
  if ((DAT_20000061 != '\0') && (DAT_20000060 == '\0')) {
    DAT_20000061 = '\0';
    bVar2 = (byte)_DAT_2000005c;
    bVar3 = (byte)((uint)_DAT_2000005c >> 8);
    bVar4 = (byte)((uint)_DAT_2000005c >> 0x10);
    bVar1 = (byte)((uint)_DAT_2000005c >> 0x18);
    iVar6 = LZCOUNT((uint)(byte)((((((((bVar2 & 1) << 1 | bVar2 >> 1 & 1) << 1 | bVar2 >> 2 & 1) <<
                                     1 | bVar2 >> 3 & 1) << 1 | bVar2 >> 4 & 1) << 1 |
                                  bVar2 >> 5 & 1) << 1 | bVar2 >> 6 & 1) << 1 | bVar2 >> 7) << 0x18
                    | (uint)(byte)((((((((bVar3 & 1) << 1 | bVar3 >> 1 & 1) << 1 | bVar3 >> 2 & 1)
                                       << 1 | bVar3 >> 3 & 1) << 1 | bVar3 >> 4 & 1) << 1 |
                                    bVar3 >> 5 & 1) << 1 | bVar3 >> 6 & 1) << 1 | bVar3 >> 7) <<
                      0x10 | (uint)(byte)((((((((bVar4 & 1) << 1 | bVar4 >> 1 & 1) << 1 |
                                              bVar4 >> 2 & 1) << 1 | bVar4 >> 3 & 1) << 1 |
                                            bVar4 >> 4 & 1) << 1 | bVar4 >> 5 & 1) << 1 |
                                          bVar4 >> 6 & 1) << 1 | bVar4 >> 7) << 8 |
                    (uint)(byte)((((((((bVar1 & 1) << 1 | bVar1 >> 1 & 1) << 1 | bVar1 >> 2 & 1) <<
                                     1 | bVar1 >> 3 & 1) << 1 | bVar1 >> 4 & 1) << 1 |
                                  bVar1 >> 5 & 1) << 1 | bVar1 >> 6 & 1) << 1 | bVar1 >> 7));
    iVar5 = *(int *)(&DAT_20000074 + iVar6 * 4);
    _DAT_20000070 = iVar5;
    if (iVar5 == 0) {
      FUN_00018e44(s_next_run_thread_is_null__why__0001beba);
      bVar8 = (bool)isCurrentModePrivileged();
      if (bVar8) {
        enableIRQinterrupts((uVar7 & 1) == 1);
      }
      return;
    }
    *(undefined4 *)(&DAT_20000074 + iVar6 * 4) = *(undefined4 *)(iVar5 + 0x24);
    if (iVar5 != _DAT_2000006c) {
      _DAT_e000ed04 = _DAT_e000ed04 | 0x10000000;
      bVar8 = (bool)isCurrentModePrivileged();
      if (bVar8) {
        enableIRQinterrupts((uVar7 & 1) == 1);
      }
      return;
    }
    if (*(int *)(_DAT_2000006c + 0x24) != iVar5) {
      FUN_00018e44(s_next___s_____current_thread__why_0001be96,*(undefined4 *)(iVar5 + 0x2c));
    }
  }
  bVar8 = (bool)isCurrentModePrivileged();
  if (bVar8) {
    enableIRQinterrupts((uVar7 & 1) == 1);
  }
  return;
}


