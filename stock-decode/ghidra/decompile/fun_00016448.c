/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00016448  entry: 0x00016448
 * Size: 360 bytes   Signature: undefined FUN_00016448(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00016448(int param_1,byte *param_2)

{
  byte bVar1;
  bool bVar2;
  bool bVar3;
  uint local_2c;
  byte *local_28;
  undefined4 local_c;
  
  if (((int)((uint)*param_2 * 0x1000000) < 0) || ((*param_2 & 0x1f) != 0)) {
    local_c = 0xffffffff;
  }
  else {
    bVar1 = param_2[2];
    if (*(byte *)(param_1 + 0xdb) != bVar1) {
      local_28 = &DAT_0001c7e8;
      local_2c = (uint)_DAT_0001c7ea;
      bVar3 = false;
      bVar2 = false;
      while (0 < (int)local_2c) {
        if (local_28[1] == 2) {
          if (local_28[5] == bVar1) {
            bVar2 = true;
            bVar3 = false;
            goto LAB_00016574;
          }
          if (bVar2) break;
          local_2c = local_2c - *(ushort *)(local_28 + 2);
          local_28 = local_28 + *(ushort *)(local_28 + 2);
        }
        else {
          if (local_28[1] == 4) {
            bVar3 = false;
            if (local_28[3] == 0) {
              bVar3 = local_28[4] != 0;
            }
          }
          else if ((local_28[1] == 5) && (bVar3)) {
            FUN_000153f8(param_1,local_28);
          }
LAB_00016574:
          local_2c = local_2c - *local_28;
          local_28 = local_28 + *local_28;
        }
      }
      if (bVar2) {
        *(byte *)(param_1 + 0xdb) = bVar1;
        return 0;
      }
      return 0xffffffff;
    }
    local_c = 0;
  }
  return local_c;
}


