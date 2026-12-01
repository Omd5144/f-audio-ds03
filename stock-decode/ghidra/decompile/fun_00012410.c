/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00012410  entry: 0x00012410
 * Size: 518 bytes   Signature: undefined FUN_00012410(void)
 */

undefined4 FUN_00012410(int param_1,byte *param_2)

{
  byte bVar1;
  bool bVar2;
  bool bVar3;
  uint local_40;
  uint local_3c;
  uint local_2c;
  byte *local_28;
  undefined4 local_c;
  
  if (((int)((uint)*param_2 * 0x1000000) < 0) || ((*param_2 & 0x1f) != 0)) {
    local_c = 0xffffffff;
  }
  else {
    bVar1 = param_2[2];
    if (*(byte *)(param_1 + 0xdb) != bVar1) {
      local_2c = (uint)*(ushort *)(*(byte **)(param_1 + 0xec) + 2);
      bVar3 = false;
      bVar2 = false;
      local_28 = *(byte **)(param_1 + 0xec);
      while (0 < (int)local_2c) {
        if (local_28[1] == 2) {
          if (local_28[5] == bVar1) {
            for (local_3c = 0; local_3c < 8; local_3c = local_3c + 1) {
              *(undefined1 *)(local_3c + param_1 + 0x178) = 0xff;
            }
            for (local_40 = 1; (int)local_40 < 8; local_40 = local_40 + 1) {
              if ((*(uint *)(param_1 + 0xa0) >> (local_40 & 0xff) & 1) != 0) {
                FUN_00015498(param_1,local_40 & 0xff);
              }
              if ((int)((*(uint *)(param_1 + 0xa0) >> (local_40 & 0xff)) * 0x8000) < 0) {
                FUN_00015498(param_1,local_40 & 0xff | 0x80);
              }
            }
            *(undefined4 *)(param_1 + 0xa0) = 0x10001;
            *(undefined4 *)(param_1 + 0xa4) = 0;
            *(byte **)(param_1 + 0x148) = local_28;
            *(byte *)(param_1 + 0x170) = local_28[4];
            bVar2 = true;
            bVar3 = false;
            goto LAB_000125da;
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
LAB_000125da:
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


