/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00006518  entry: 0x00006518
 * Size: 168 bytes   Signature: undefined FUN_00006518(void)
 */

void FUN_00006518(void)

{
  bool bVar1;
  int iVar2;
  uint local_14;
  byte local_b [3];
  
  do {
    bVar1 = false;
    for (local_14 = 0; (int)local_14 < 3; local_14 = local_14 + 1) {
      iVar2 = FUN_0000e230(0,local_14 & 0xff,local_b + local_14);
      if (iVar2 != 0) {
        return;
      }
    }
    if ((local_b[0] & 0xfc) != 0) {
      iVar2 = FUN_0000e290(0,0,local_b[0] & 3);
      if (iVar2 != 0) {
        return;
      }
      bVar1 = true;
    }
    if ((int)((uint)local_b[1] * 0x2000000) < 0) {
      iVar2 = FUN_0000e290(0,1,local_b[1] & 0xbf);
      if (iVar2 != 0) {
        return;
      }
      bVar1 = true;
    }
  } while (bVar1);
  return;
}


