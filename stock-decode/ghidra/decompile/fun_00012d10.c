/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00012d10  entry: 0x00012d10
 * Size: 144 bytes   Signature: undefined FUN_00012d10(void)
 */

undefined4 FUN_00012d10(int param_1)

{
  int iVar1;
  uint uVar2;
  uint local_24;
  undefined4 local_c;
  
  local_24 = (uint)*(ushort *)(param_1 + 0x30) * 4;
  iVar1 = FUN_0000e308();
  uVar2 = iVar1 + 0xdfdfb580;
  if (uVar2 < local_24) {
    local_24 = local_24 - uVar2;
  }
  else {
    local_24 = (local_24 - uVar2) + 0x10000;
  }
  local_24 = local_24 >> 3;
  if (*(int *)(param_1 + 0x2c) == 0) {
    *(uint *)(param_1 + 0x2c) = local_24;
    local_c = 0;
  }
  else if (local_24 == *(uint *)(param_1 + 0x2c)) {
    local_c = 0;
  }
  else if (*(int *)(param_1 + 0x2c) < (int)local_24) {
    local_c = 0xffffffff;
  }
  else {
    local_c = 1;
  }
  return local_c;
}


