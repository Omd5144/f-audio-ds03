/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000be70  entry: 0x0000be70
 * Size: 172 bytes   Signature: undefined FUN_0000be70(void)
 */

void FUN_0000be70(undefined4 *param_1,undefined4 *param_2,int param_3)

{
  int iVar1;
  int local_1c;
  undefined4 *local_18;
  
  local_1c = 0;
  local_18 = param_2;
  while( true ) {
    if (param_3 <= local_1c) {
      return;
    }
    iVar1 = FUN_0000c3a8(param_1,*local_18);
    if (iVar1 == 0) break;
    local_1c = local_1c + 4;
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
  *(undefined1 *)(param_1 + 0xd) = 0;
  param_1[4] = 0xc281;
  FUN_0000c280(param_1,local_18,(int)param_2 + (param_3 - (int)local_18));
  return;
}


