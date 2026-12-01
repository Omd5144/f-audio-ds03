/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000c280  entry: 0x0000c280
 * Size: 296 bytes   Signature: undefined FUN_0000c280(void)
 */

void FUN_0000c280(undefined4 *param_1,uint *param_2,int param_3)

{
  int local_20;
  uint local_1c;
  uint *local_18;
  
  local_1c = (uint)*(ushort *)(param_1 + 0xc);
  local_20 = 0;
  local_18 = param_2;
  while( true ) {
    if (param_3 <= local_20) {
      *(short *)(param_1 + 0xc) = (short)local_1c;
      return;
    }
    if (((((*local_18 & 0xff0000ff) == 0x5000000) && ((local_18[1] & 0xff0000ff) == 0x5000000)) &&
        ((local_18[2] & 0xff0000ff) == 0xfa000000)) && ((local_18[3] & 0xff0000ff) == 0xfa000000))
    break;
    *(uint *)(&DAT_20204a80 + local_1c * 4) = *local_18;
    local_1c = local_1c + 1;
    if (0x3fff < local_1c) {
      local_1c = 0;
    }
    local_20 = local_20 + 4;
    local_18 = local_18 + 1;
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
  param_1[4] = 0xbe71;
  FUN_0000be70(param_1,local_18,(int)param_2 + (param_3 - (int)local_18));
  return;
}


