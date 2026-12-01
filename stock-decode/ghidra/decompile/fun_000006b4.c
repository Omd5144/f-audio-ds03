/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000006b4  entry: 0x000006b4
 * Size: 26 bytes   Signature: undefined FUN_000006b4(void)
 */

void FUN_000006b4(void)

{
  code *pcVar1;
  byte bVar2;
  
  pcVar1 = DAT_000006d0;
  for (bVar2 = 1; bVar2 < 5; bVar2 = bVar2 + 1) {
    FUN_00000678();
    (*pcVar1)(5);
  }
  return;
}


