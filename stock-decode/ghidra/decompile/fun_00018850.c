/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00018850  entry: 0x00018850
 * Size: 32 bytes   Signature: undefined FUN_00018850(void)
 */

void FUN_00018850(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(param_1 + 0x30);
  *(undefined4 *)(param_2 + 0x10) = 0;
  if (iVar1 == 0) {
    *(int *)(param_1 + 0x30) = param_2;
    return;
  }
  do {
    iVar2 = iVar1;
    iVar1 = *(int *)(iVar2 + 0x10);
  } while (iVar1 != 0);
  *(int *)(iVar2 + 0x10) = param_2;
  return;
}


