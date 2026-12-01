/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d78c  entry: 0x0001d78c
 * Size: 22 bytes   Signature: undefined FUN_0001d78c(void)
 */

void FUN_0001d78c(void)

{
  int iVar1;
  code *pcVar2;
  int iVar3;
  
  pcVar2 = DAT_0001d7a8;
  iVar1 = DAT_0001d7a4;
  for (iVar3 = 0; iVar3 != 0x1c; iVar3 = iVar3 + 1) {
    (*pcVar2)(*(undefined1 *)(iVar1 + iVar3));
  }
  return;
}


