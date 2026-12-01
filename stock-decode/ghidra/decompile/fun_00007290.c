/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00007290  entry: 0x00007290
 * Size: 126 bytes   Signature: undefined FUN_00007290(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00007290(int param_1,int param_2)

{
  if (((*(uint *)(param_1 + 0x10) & 1) != 0) && (_DAT_20008954 != (code *)0x0)) {
    (*_DAT_20008954)(param_1,*(undefined4 *)(param_2 * 4 + 0x20008940));
  }
  if (((*(uint *)(param_1 + 0x110) & 1) != 0) && (_DAT_2000896c != (code *)0x0)) {
    (*_DAT_2000896c)(param_1,*(undefined4 *)(param_2 * 4 + 0x20008958));
  }
  DataSynchronizationBarrier(0xf);
  return;
}


