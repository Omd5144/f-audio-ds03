/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00015440  entry: 0x00015440
 * Size: 86 bytes   Signature: undefined FUN_00015440(void)
 */

void FUN_00015440(int param_1,byte param_2)

{
  int iVar1;
  
  iVar1 = *(int *)(param_1 + 4);
  if ((param_2 & 1) == 0) {
    *(uint *)(iVar1 + 0x184) = *(uint *)(iVar1 + 0x184) & 0xfeffffff;
  }
  else {
    *(uint *)(iVar1 + 0x184) = *(uint *)(iVar1 + 0x184) | 0x1000000;
  }
  *(uint *)(iVar1 + 0x140) = *(uint *)(iVar1 + 0x140) | 1;
  FUN_0000a1e8((int)*(short *)(param_1 + 0x10));
  return;
}


