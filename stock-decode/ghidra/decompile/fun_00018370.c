/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00018370  entry: 0x00018370
 * Size: 200 bytes   Signature: undefined FUN_00018370(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_00018370(int param_1,int param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  int iVar5;
  int iVar6;
  
  if ((param_1 != 0) && (iVar5 = *(int *)(param_1 + 4), iVar5 != 0)) {
    do {
      iVar6 = *(int *)(iVar5 + 0x24);
      *(undefined4 *)(iVar5 + 0x1c) = 0x3000;
      FUN_00017ea8(iVar5,1);
      iVar5 = iVar6;
    } while (iVar6 != 0);
    if (((param_2 != 0) && (DAT_20000061 != '\0')) && (DAT_20000060 == '\0')) {
      DAT_20000061 = '\0';
      bVar2 = (byte)_DAT_2000005c;
      bVar3 = (byte)((uint)_DAT_2000005c >> 8);
      bVar4 = (byte)((uint)_DAT_2000005c >> 0x10);
      bVar1 = (byte)((uint)_DAT_2000005c >> 0x18);
      iVar6 = LZCOUNT((uint)(byte)((((((((bVar2 & 1) << 1 | bVar2 >> 1 & 1) << 1 | bVar2 >> 2 & 1)
                                       << 1 | bVar2 >> 3 & 1) << 1 | bVar2 >> 4 & 1) << 1 |
                                    bVar2 >> 5 & 1) << 1 | bVar2 >> 6 & 1) << 1 | bVar2 >> 7) <<
                      0x18 | (uint)(byte)((((((((bVar3 & 1) << 1 | bVar3 >> 1 & 1) << 1 |
                                              bVar3 >> 2 & 1) << 1 | bVar3 >> 3 & 1) << 1 |
                                            bVar3 >> 4 & 1) << 1 | bVar3 >> 5 & 1) << 1 |
                                          bVar3 >> 6 & 1) << 1 | bVar3 >> 7) << 0x10 |
                      (uint)(byte)((((((((bVar4 & 1) << 1 | bVar4 >> 1 & 1) << 1 | bVar4 >> 2 & 1)
                                       << 1 | bVar4 >> 3 & 1) << 1 | bVar4 >> 4 & 1) << 1 |
                                    bVar4 >> 5 & 1) << 1 | bVar4 >> 6 & 1) << 1 | bVar4 >> 7) << 8 |
                      (uint)(byte)((((((((bVar1 & 1) << 1 | bVar1 >> 1 & 1) << 1 | bVar1 >> 2 & 1)
                                       << 1 | bVar1 >> 3 & 1) << 1 | bVar1 >> 4 & 1) << 1 |
                                    bVar1 >> 5 & 1) << 1 | bVar1 >> 6 & 1) << 1 | bVar1 >> 7));
      iVar5 = *(int *)(&DAT_20000074 + iVar6 * 4);
      _DAT_20000070 = iVar5;
      if (iVar5 == 0) {
        FUN_00018e44(s_next_run_thread_is_null__why__0001beba);
      }
      else {
        *(undefined4 *)(&DAT_20000074 + iVar6 * 4) = *(undefined4 *)(iVar5 + 0x24);
        if (iVar5 == _DAT_2000006c) {
          if (*(int *)(_DAT_2000006c + 0x24) != iVar5) {
            FUN_00018e44(s_next___s_____current_thread__why_0001be96,*(undefined4 *)(iVar5 + 0x2c));
          }
        }
        else {
          _DAT_e000ed04 = _DAT_e000ed04 | 0x10000000;
        }
      }
    }
  }
  return param_1 != 0;
}


