/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000cb98  entry: 0x0000cb98
 * Size: 142 bytes   Signature: undefined FUN_0000cb98(void)
 */

short * FUN_0000cb98(short *param_1,uint param_2)

{
  byte bVar1;
  short sVar2;
  uint uVar3;
  short *psVar4;
  short local_14;
  int local_c;
  uint local_8;
  short *local_4;
  
  local_8 = param_2;
  local_4 = param_1;
  for (local_c = 0; local_c < 4; local_c = local_c + 1) {
    uVar3 = (local_8 & 0xff) >> 4;
    bVar1 = (byte)local_8 & 0xf;
    local_8 = local_8 >> 8;
    local_14 = (short)uVar3;
    if ((byte)uVar3 < 10) {
      local_14 = local_14 + 0x30;
    }
    else {
      local_14 = local_14 + 0x37;
    }
    psVar4 = local_4 + 1;
    *local_4 = local_14;
    if (bVar1 < 10) {
      sVar2 = bVar1 + 0x30;
    }
    else {
      sVar2 = bVar1 + 0x37;
    }
    local_4 = local_4 + 2;
    *psVar4 = sVar2;
  }
  return local_4;
}


