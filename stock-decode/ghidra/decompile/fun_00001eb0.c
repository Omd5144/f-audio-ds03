/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00001eb0  entry: 0x00001eb0
 * Size: 80 bytes   Signature: undefined FUN_00001eb0(void)
 */

void FUN_00001eb0(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0;
  do {
    FUN_00008d70(uVar1 | 0xb0,0);
    FUN_00008d70(0,0);
    FUN_00008d70(0x10,0);
    iVar2 = 0x80;
    do {
      FUN_00008d70(0,1);
      iVar2 = iVar2 + -1;
    } while (iVar2 != 0);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 4);
  FUN_00001f00(1,0x10);
  FUN_00001f20();
  FUN_00001f00(2,0x19);
  FUN_00001f20();
  return;
}


