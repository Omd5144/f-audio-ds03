/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000006d4  entry: 0x000006d4
 * Size: 60 bytes   Signature: undefined FUN_000006d4(void)
 */

void FUN_000006d4(void)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = DAT_0000071c;
  piVar1 = DAT_00000718;
  *DAT_00000710 = *DAT_00000710 | 0x1000000;
  *DAT_00000714 = *DAT_00000714 | 1;
  if ((*piVar1 == iVar2) && (iVar3 = FUN_00000720(), iVar3 != 0)) {
    return;
  }
  for (iVar3 = 0; iVar3 != 0x1d; iVar3 = iVar3 + 1) {
    piVar1[iVar3] = 0;
  }
  *piVar1 = iVar2;
  return;
}


