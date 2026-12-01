/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000f948  entry: 0x0000f948
 * Size: 150 bytes   Signature: undefined FUN_0000f948(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000f948(int param_1,int param_2,byte param_3)

{
  undefined4 uVar1;
  int local_18;
  
  if (param_1 != 0) {
    for (local_18 = 0; local_18 < param_1; local_18 = local_18 + 1) {
      *(undefined1 *)((short)_DAT_200005b0 + 0x200003ae) = *(undefined1 *)(param_2 + local_18);
      _DAT_200005ae = _DAT_200005ae + 1;
      _DAT_200005b0 = _DAT_200005b0 + 1;
      if (0x1ff < _DAT_200005b0) {
        _DAT_200005b0 = 0;
      }
    }
    uVar1 = 1;
    if ((param_3 & 1) != 0) {
      uVar1 = 2;
    }
    FUN_00011090(0x200005f8,uVar1);
  }
  return;
}


