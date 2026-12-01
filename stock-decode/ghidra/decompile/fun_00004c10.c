/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004c10  entry: 0x00004c10
 * Size: 268 bytes   Signature: undefined FUN_00004c10(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00004c10(byte *param_1)

{
  uint local_c;
  uint local_8;
  
  local_c = 0;
  _DAT_400d8080 = *(uint *)(param_1 + 4) & 0x3fffffff;
  _DAT_400d8090 = *(uint *)(param_1 + 8) & 0x3fffffff;
  local_8 = ((_DAT_400d8070 & 0xfffe3fff) + (uint)(ushort)((ushort)param_1[0xc] << 0xe) + 0x10000 &
            0xffffcf80) + (*param_1 & 0x7f) + 0x2000;
  switch(param_1[1]) {
  case 2:
    local_8 = local_8 | 0x80000;
    break;
  default:
    local_8 = local_8 | 0x100000;
    break;
  case 4:
    local_8 = local_8 | 0x100000;
    local_c = 0x808000;
    break;
  case 8:
    local_8 = local_8 | 0x80000;
    local_c = 0x808000;
    break;
  case 0x10:
    local_c = 0x808000;
  }
  _DAT_400d8170 = _DAT_400d8170 & 0xff7f7fff | local_c;
  do {
  } while (-1 < (int)local_8);
  _DAT_400d8070 = local_8 & 0xfffeffff;
  return;
}


