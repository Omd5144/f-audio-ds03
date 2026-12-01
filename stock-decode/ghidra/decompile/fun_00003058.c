/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00003058  entry: 0x00003058
 * Size: 114 bytes   Signature: undefined FUN_00003058(void)
 */

void FUN_00003058(byte param_1,int param_2,int param_3)

{
  int iVar1;
  uint uVar2;
  byte local_e;
  byte local_d;
  
  for (local_d = 0; local_d < 4; local_d = local_d + 1) {
    for (local_e = 0; local_e < 4; local_e = local_e + 1) {
      uVar2 = (uint)local_e;
      iVar1 = param_2 + (uint)local_d * 4;
      *(byte *)(iVar1 + uVar2) =
           *(byte *)(iVar1 + uVar2) ^
           *(byte *)(param_3 + (uint)param_1 * 0x10 + (uint)local_d * 4 + uVar2);
    }
  }
  return;
}


