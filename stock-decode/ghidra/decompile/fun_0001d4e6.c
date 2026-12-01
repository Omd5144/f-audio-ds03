/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0001d4e6  entry: 0x0001d4e6
 * Size: 110 bytes   Signature: undefined FUN_0001d4e6(void)
 */

void FUN_0001d4e6(int param_1,uint param_2,undefined4 param_3,undefined4 param_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  byte bVar6;
  
  for (uVar5 = 0; (uVar5 & 0xff) < 4; uVar5 = uVar5 + 1) {
    uVar2 = 3 - uVar5;
    uVar1 = UnsignedSaturate((param_2 & 0xff) - (uVar2 * 8 & 0xff),8);
    UnsignedSaturate((param_2 >> 8 & 0xff) - ((uVar2 & 0x1fffffff) >> 5 & 0xff),8);
    UnsignedSaturate((param_2 >> 0x10 & 0xff) - ((uVar2 & 0x1fffffff) >> 0xd & 0xff),8);
    UnsignedSaturate((param_2 >> 0x18) - ((uVar2 & 0x1fffffff) >> 0x15),8);
    bVar6 = 0;
    uVar3 = 8 - (uVar1 & 0xff);
    uVar4 = uVar3 & 0xffff;
    if ((uVar2 & 0x1f) * 8 < param_2) {
      bVar6 = (byte)(0xff << (uVar3 & 0xff));
    }
    if (7 < (uVar1 & 0xff)) {
      bVar6 = 0xff;
    }
    if (*(char *)(param_1 + 0x20) == '\0') {
      FUN_0001d554(uVar5 & 0xff,0x7f,0,uVar4,param_4);
    }
    else {
      FUN_0001d554(uVar2 & 0xff,0,*(char *)(param_1 + 0x20),uVar4,param_4);
      bVar6 = (((((((bVar6 & 1) << 1 | bVar6 >> 1 & 1) << 1 | bVar6 >> 2 & 1) << 1 | bVar6 >> 3 & 1)
                 << 1 | bVar6 >> 4 & 1) << 1 | bVar6 >> 5 & 1) << 1 | bVar6 >> 6 & 1) << 1 |
              bVar6 >> 7;
    }
    FUN_00008d70(bVar6,1);
  }
  return;
}


