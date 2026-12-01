/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001cb54  entry: 0x0001cb54
 * Size: 34 bytes   Signature: undefined FUN_0001cb54(void)
 */

void FUN_0001cb54(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = DAT_0001cb78;
  *(undefined2 *)(param_1 + 4) = 0x28;
  for (iVar2 = 0; iVar2 != 4; iVar2 = iVar2 + 1) {
    FUN_0001da90(param_1,*(undefined1 *)(iVar1 + iVar2),param_2);
  }
  return;
}


