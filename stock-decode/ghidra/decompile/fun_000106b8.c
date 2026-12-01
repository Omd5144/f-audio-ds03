/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000106b8  entry: 0x000106b8
 * Size: 206 bytes   Signature: undefined FUN_000106b8(void)
 */

void FUN_000106b8(int param_1)

{
  byte bVar1;
  uint uVar2;
  byte local_22;
  byte local_21;
  undefined1 auStack_1e [16];
  undefined1 local_e;
  int local_c;
  
  local_c = param_1;
  bVar1 = FUN_0000268e(param_1);
  uVar2 = 0x10 - bVar1 >> 1;
  for (local_21 = 0; local_21 < (byte)uVar2; local_21 = local_21 + 1) {
    auStack_1e[local_21] = 0x20;
  }
  local_22 = 0;
  for (; (uint)local_21 < (uVar2 & 0xff) + (uint)bVar1; local_21 = local_21 + 1) {
    auStack_1e[local_21] = *(undefined1 *)(local_c + (uint)local_22);
    local_22 = local_22 + 1;
  }
  for (; local_21 < 0x10; local_21 = local_21 + 1) {
    auStack_1e[local_21] = 0x20;
  }
  local_e = 0;
  FUN_00010458(0,1,auStack_1e);
  return;
}


