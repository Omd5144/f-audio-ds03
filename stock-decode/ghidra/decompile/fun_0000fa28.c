/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000fa28  entry: 0x0000fa28
 * Size: 386 bytes   Signature: undefined FUN_0000fa28(void)
 */

byte FUN_0000fa28(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined1 *puVar3;
  uint uVar4;
  byte local_149;
  undefined1 *local_148 [9];
  undefined1 auStack_122 [270];
  int local_14;
  int local_10;
  byte local_9;
  
  local_14 = param_2;
  local_10 = param_1;
  FUN_00002678(auStack_122,0x10e);
  local_148[7] = (undefined1 *)0x0;
  local_148[6] = (undefined1 *)0x0;
  local_148[5] = (undefined1 *)0x0;
  local_148[4] = (undefined1 *)0x0;
  local_148[3] = (undefined1 *)0x0;
  local_148[2] = (undefined1 *)0x0;
  local_148[1] = (undefined1 *)0x0;
  local_148[0] = (undefined1 *)0x0;
  local_149 = 0;
  local_148[8] = auStack_122;
  while( true ) {
    if (((local_14 < 1 || 7 < local_149) ||
        (local_10 = FUN_00011370(local_10,&local_14), local_10 == 0)) || (local_14 == 0))
    goto LAB_0000fb5c;
    iVar1 = FUN_00011180(local_10,0x20,9);
    if (iVar1 == 0) break;
    iVar2 = iVar1 - local_10;
    uVar4 = (uint)local_149;
    local_149 = local_149 + 1;
    local_148[uVar4] = local_148[8];
    FUN_00002642(local_148[8],local_10,iVar2);
    puVar3 = local_148[8] + iVar2;
    local_148[8] = puVar3 + 1;
    *puVar3 = 0;
    local_14 = local_14 - iVar2;
    local_10 = iVar1 + 1;
  }
  iVar1 = FUN_00011180(local_10,0xd,10);
  if (iVar1 == 0) {
    local_148[local_149] = local_148[8];
    FUN_0000269c(local_148[8],local_10);
  }
  else {
    iVar1 = iVar1 - local_10;
    local_148[local_149] = local_148[8];
    FUN_00002642(local_148[8],local_10,iVar1);
    puVar3 = local_148[8] + iVar1;
    local_148[8] = puVar3 + 1;
    *puVar3 = 0;
  }
  local_149 = local_149 + 1;
LAB_0000fb5c:
  if (local_149 == 0) {
    local_9 = 0;
  }
  else {
    local_9 = FUN_0000fbb0(local_148,local_149);
    if ((local_9 & 1) == 0) {
      FUN_00018e44(s_unkonw_read_buf____s_0001c623,local_10);
    }
    local_9 = local_9 & 1;
  }
  return local_9;
}


