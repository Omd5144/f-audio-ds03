/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007fb8  entry: 0x00007fb8
 * Size: 342 bytes   Signature: undefined FUN_00007fb8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00007fb8(void)

{
  uint uVar1;
  uint uVar2;
  int local_20;
  undefined1 auStack_15 [8];
  byte local_d;
  undefined4 local_c;
  
  local_c = _DAT_40184014;
  uVar1 = local_c;
  local_c._2_1_ = (byte)(_DAT_40184014 >> 0x10);
  if (((int)((uint)local_c._2_1_ * 0x2000000) < 0) && ((int)(_DAT_40184018 * 0x200) < 0)) {
    if (DAT_200005f4 == DAT_20000714) {
      _DAT_40184018 = _DAT_40184018 & 0xffbfffff;
    }
    else {
      uVar2 = (uint)DAT_200005f4;
      DAT_200005f4 = DAT_200005f4 + 1;
      _DAT_4018401c = (uint)*(byte *)(uVar2 + 0x20000608);
    }
  }
  local_d = 0;
  if (((int)((uint)local_c._2_1_ * 0x8000000) < 0) && ((int)(_DAT_40184018 * 0x800) < 0)) {
    local_d = 1;
  }
  if (((int)((uint)local_c._2_1_ * 0x4000000) < 0) && ((int)(_DAT_40184018 * 0x400) < 0)) {
    local_d = local_d | 2;
  }
  if (local_d != 0) {
    uVar2 = (_DAT_4018402c & 0x7ffffff) >> 0x18;
    local_c = uVar1;
    for (local_20 = 0; local_20 < (int)uVar2; local_20 = local_20 + 1) {
      auStack_15[local_20] = (char)_DAT_4018401c;
    }
    if ((local_d & 1) != 0) {
      _DAT_40184014 = _DAT_40184014 | 0x100000;
    }
    FUN_0000f948(uVar2,auStack_15,local_d & 1);
  }
  return;
}


