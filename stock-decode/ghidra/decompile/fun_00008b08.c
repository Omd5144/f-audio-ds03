/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00008b08  entry: 0x00008b08
 * Size: 202 bytes   Signature: undefined FUN_00008b08(void)
 */

void FUN_00008b08(void)

{
  undefined1 uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  (*DAT_00008b18)();
  uVar4 = 0;
  do {
    if (0x1f < uVar4) {
      return;
    }
    for (uVar5 = 0; uVar5 < 4; uVar5 = uVar5 + 1) {
      FUN_00008d70(uVar5 | 0xb0,0);
      FUN_00008d70(0,0);
      FUN_00008d70(0x10,0);
      for (uVar6 = 0; uVar6 < 0x80; uVar6 = uVar6 + 1) {
        uVar1 = 0;
        if (uVar4 < 0x10) {
          if (((uVar6 < 0x24) || (0x5b < uVar6)) && (((uVar6 ^ uVar5 << 2) & 0xf) <= uVar4)) {
            uVar2 = 0xf - uVar4 >> 1;
            if (uVar6 < 0x24) {
              uVar2 = uVar6 + uVar2;
            }
            else {
              uVar2 = uVar6 - uVar2;
            }
            goto LAB_0001df72;
          }
        }
        else {
          if ((0x23 < uVar6) && (uVar6 < 0x5c)) {
            uVar2 = uVar4 - 0x10;
            if (uVar5 == 3) {
              if (uVar2 < 4) goto LAB_0001df7c;
              uVar2 = uVar4 - 0x14;
            }
            if (uVar6 < 0x40) {
              uVar3 = 0x40 - uVar6;
            }
            else {
              uVar3 = uVar6 - 0x40;
            }
            if (uVar2 * 5 < uVar3) goto LAB_0001df7c;
          }
          uVar2 = uVar6;
LAB_0001df72:
          uVar1 = *(undefined1 *)(uVar5 * 0x80 + uVar2 + 0x400);
        }
LAB_0001df7c:
        FUN_00008d70(uVar1,1);
      }
    }
    FUN_000188a0(0x8c);
    uVar4 = uVar4 + 1;
  } while( true );
}


