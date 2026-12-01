/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000ea28  entry: 0x0000ea28
 * Size: 262 bytes   Signature: undefined FUN_0000ea28(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000ea28(void)

{
  int local_10;
  int local_c;
  
  FUN_00003f18(0x506);
  _DAT_400e8000 = _DAT_400e8000 & 0xffffffa9 | 0x92;
  for (local_c = 0; local_c < 0x20; local_c = local_c + 1) {
    *(undefined2 *)(local_c * 0x20 + 0x400e901e) = 0;
    *(undefined2 *)(&DAT_400e901c + local_c * 0x20) = 0;
    *(undefined4 *)(&DAT_400e9018 + local_c * 0x20) = 0;
    *(undefined2 *)(local_c * 0x20 + 0x400e9016) = 0;
    *(undefined2 *)(local_c * 0x20 + 0x400e9014) = 0;
    *(undefined4 *)(local_c * 0x20 + 0x400e9010) = 0;
    *(undefined4 *)(local_c * 0x20 + 0x400e900c) = 0;
    *(undefined4 *)(local_c * 0x20 + 0x400e9008) = 0;
    *(undefined2 *)(local_c * 0x20 + 0x400e9006) = 0;
    *(undefined2 *)(local_c * 0x20 + 0x400e9004) = 0;
    *(undefined4 *)(local_c * 0x20 + 0x400e9000) = 0;
  }
  for (local_10 = 0; local_10 < 0x20; local_10 = local_10 + 1) {
    *(undefined4 *)(&DAT_400ec000 + local_10 * 4) = 0;
  }
  return;
}


