/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00010f20  entry: 0x00010f20
 * Size: 292 bytes   Signature: undefined FUN_00010f20(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00010f20(byte *param_1)

{
  ushort uVar1;
  int local_1c;
  byte local_17;
  ushort local_16;
  uint local_14;
  uint local_10;
  byte *local_c;
  
  local_10 = 0xffffffff;
  local_14 = 0;
  do {
    if (7 < local_14) {
LAB_00010f64:
      if (local_10 < 0x80000000) {
        local_c = param_1;
        if (_DAT_200002f4 < 0xfff) {
          if (**(short **)(&DAT_0001b5a8 + local_10 * 0xc) != -1) {
            FUN_00010d20(**(undefined2 **)(&DAT_0001b5a8 + local_10 * 0xc));
          }
          uVar1 = _DAT_200002f4;
          local_16 = _DAT_200002f4;
          **(ushort **)(&DAT_0001b5a8 + local_10 * 0xc) = _DAT_200002f4;
          _DAT_200002f4 = _DAT_200002f4 + 1;
          local_17 = (&DAT_0001b5ac)[local_10 * 0xc];
          local_1c = ((uint)local_17 << 0x18 | (local_17 ^ 0xff) << 0x10 | (uint)*local_c << 8) +
                     (*local_c ^ 0xff);
          FUN_0000e128(0,(uint)uVar1 * 4 + 0x20000,0,&local_1c,4);
        }
        else {
          FUN_0000d040();
        }
      }
      return;
    }
    if (param_1 == *(byte **)(&DAT_0001b5a4 + local_14 * 0xc)) {
      local_10 = local_14;
      goto LAB_00010f64;
    }
    local_14 = local_14 + 1;
  } while( true );
}


