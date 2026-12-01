/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00001e6c  entry: 0x00001e6c
 * Size: 68 bytes   Signature: undefined FUN_00001e6c(void)
 */

void FUN_00001e6c(void)

{
  uint *puVar1;
  code *pcVar2;
  
  (*DAT_00001fe0)();
  pcVar2 = DAT_00001fe8;
  puVar1 = DAT_00001fe4;
  if ((*DAT_00001fe4 & 4) == 0) {
    (*DAT_00001fe8)(0x15e);
    if ((*puVar1 & 4) == 0) {
      FUN_00001eb0();
      (*pcVar2)(900);
      while (*DAT_00001fec == 0) {
        (*pcVar2)(100);
      }
      (*DAT_00001ff0)(DAT_00001fec);
      do {
        (*pcVar2)(100);
      } while( true );
    }
  }
  return;
}


