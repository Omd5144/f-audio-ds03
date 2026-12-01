/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000f748  entry: 0x0000f748
 * Size: 506 bytes   Signature: undefined FUN_0000f748(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000f748(void)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  uint local_30;
  byte bStack_25;
  int local_24;
  uint local_20;
  int local_10;
  
  local_10 = 0;
  bVar2 = false;
  FUN_0000edf8();
  FUN_00006518();
  _DAT_200002f4 = 0;
  for (local_20 = 0; local_20 < 8; local_20 = local_20 + 1) {
    **(undefined2 **)(&DAT_0001b5a8 + local_20 * 0xc) = 0xffff;
    **(undefined1 **)(&DAT_0001b5a4 + local_20 * 0xc) = (&DAT_0001b5ad)[local_20 * 0xc];
  }
  local_24 = 0;
  do {
    if (0xfff < local_24) {
      if (((bVar2) || (_DAT_200002f4 == 0)) || (0xfff < local_10)) {
        if (_DAT_200002f4 == 0x1000) {
          FUN_0000d040();
        }
      }
      else {
        FUN_0000d1f0();
      }
      return;
    }
    iVar3 = *(int *)(local_24 * 4 + 0x60020000);
    if (iVar3 == -1) {
      local_10 = local_10 + 1;
    }
    else if (iVar3 != 0) {
      bStack_25 = (byte)((uint)iVar3 >> 0x18);
      bVar1 = (byte)((uint)iVar3 >> 8);
      _DAT_200002f4 = (short)local_24 + 1;
      if ((bStack_25 == (byte)((byte)((uint)iVar3 >> 0x10) ^ 0xff)) &&
         (bVar1 == (byte)((byte)iVar3 ^ 0xff))) {
        for (local_30 = 0; local_30 < 8; local_30 = local_30 + 1) {
          if ((&DAT_0001b5ac)[local_30 * 0xc] == bStack_25) {
            bVar2 = true;
            **(byte **)(&DAT_0001b5a4 + local_30 * 0xc) = bVar1;
            if (**(short **)(&DAT_0001b5a8 + local_30 * 0xc) != -1) {
              FUN_00010d20(**(undefined2 **)(&DAT_0001b5a8 + local_30 * 0xc));
            }
            **(short **)(&DAT_0001b5a8 + local_30 * 0xc) = (short)local_24;
            break;
          }
        }
      }
    }
    local_24 = local_24 + 1;
  } while( true );
}


