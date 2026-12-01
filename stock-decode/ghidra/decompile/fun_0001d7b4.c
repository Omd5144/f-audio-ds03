/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d7b4  entry: 0x0001d7b4
 * Size: 70 bytes   Signature: undefined FUN_0001d7b4(void)
 */

void FUN_0001d7b4(int *param_1,undefined4 param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar2 = FUN_0001d800(param_2);
  iVar4 = 0;
  iVar2 = DAT_0001d7fc + iVar2 * 5;
  while( true ) {
    cVar1 = (char)param_1[1];
    iVar3 = (int)cVar1;
    if (iVar4 == 5) break;
    if (-1 < iVar3) {
      *(char *)(*param_1 + iVar3) = *(char *)(iVar2 + iVar4) << *(sbyte *)((int)param_1 + 5);
      cVar1 = (char)param_1[1];
    }
    *(char *)(param_1 + 1) = cVar1 + '\x01';
    iVar4 = iVar4 + 1;
  }
  if (-1 < iVar3) {
    *(undefined1 *)(*param_1 + iVar3) = 0;
    cVar1 = (char)param_1[1];
  }
  *(char *)(param_1 + 1) = cVar1 + '\x01';
  return;
}


