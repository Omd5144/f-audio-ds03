/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000c0f8  entry: 0x0000c0f8
 * Size: 292 bytes   Signature: undefined FUN_0000c0f8(void)
 */

void FUN_0000c0f8(undefined4 *param_1,byte *param_2,int param_3)

{
  byte *pbVar1;
  byte *pbVar2;
  byte bVar3;
  int local_20;
  uint local_1c;
  byte *local_18;
  
  local_1c = (uint)*(ushort *)(param_1 + 0xc);
  local_20 = 0;
  local_18 = param_2;
  while( true ) {
    if (param_3 <= local_20) {
      *(short *)(param_1 + 0xc) = (short)local_1c;
      return;
    }
    if (((local_18[2] == local_18[5]) && (local_18[8] == local_18[0xb])) &&
       (((local_18[2] == 5 && (local_18[8] == 0xfa)) ||
        ((local_18[2] == 0xfa && (local_18[8] == 5)))))) break;
    bVar3 = *local_18;
    pbVar1 = local_18 + 1;
    pbVar2 = local_18 + 2;
    local_18 = local_18 + 3;
    *(uint *)(&DAT_20204a80 + local_1c * 4) =
         (uint)bVar3 << 8 | (uint)*pbVar1 << 0x10 | (uint)*pbVar2 << 0x18;
    local_1c = local_1c + 1;
    if (0x3fff < local_1c) {
      local_1c = 0;
    }
    local_20 = local_20 + 3;
  }
  if (*(char *)((int)param_1 + 0x35) != '\0') {
    FUN_000179b8(*param_1,6,0);
    *(undefined1 *)((int)param_1 + 0x35) = 0;
    *(undefined1 *)((int)param_1 + 0x37) = 0;
    FUN_00012b78(param_1[3],0);
  }
  *(undefined2 *)(param_1 + 0xc) = 0;
  *(undefined1 *)((int)param_1 + 0x36) = 0;
  *(undefined1 *)(param_1 + 0xd) = 1;
  param_1[4] = 0xbdb1;
  FUN_0000bdb0(param_1,local_18,param_2 + (param_3 - (int)local_18));
  return;
}


