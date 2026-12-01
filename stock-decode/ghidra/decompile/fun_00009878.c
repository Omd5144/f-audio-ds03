/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00009878  entry: 0x00009878
 * Size: 362 bytes   Signature: undefined FUN_00009878(void)
 */

void FUN_00009878(undefined4 *param_1,byte *param_2)

{
  byte bVar1;
  int iVar2;
  uint local_18;
  undefined4 local_14;
  byte *local_10;
  undefined4 *local_c;
  
  local_14 = 0;
  local_18 = 0xffffffff;
  local_10 = param_2;
  local_c = param_1;
  if (((-1 < (int)((uint)*param_2 * 0x1000000)) && (*(short *)(param_2 + 6) != 0)) &&
     (bVar1 = FUN_00015020(param_1,0,param_1[0x2c],*(undefined2 *)(param_2 + 6)), (bVar1 & 1) != 0))
  {
    do {
    } while ((*(uint *)(local_c[1] + 0x1bc) & 1) == 0);
  }
  bVar1 = *local_10 & 0x60;
  if ((*local_10 & 0x60) == 0) {
    if (local_c[0x2e] != 0) {
      local_18 = (*(code *)local_c[0x2e])(*local_c,local_10,&local_14);
    }
  }
  else if (bVar1 == 0x20) {
    if (local_c[0x2f] != 0) {
      local_18 = (*(code *)local_c[0x2f])(*local_c,local_10,&local_14);
    }
  }
  else if ((bVar1 == 0x40) && (local_c[0x30] != 0)) {
    local_18 = (*(code *)local_c[0x30])(*local_c,local_10,&local_14);
  }
  if (local_18 < 0x80000000) {
    if ((int)(uint)*(ushort *)(local_10 + 6) < (int)local_18) {
      local_18 = (uint)*(ushort *)(local_10 + 6);
    }
    iVar2 = FUN_00015020(local_c,0x80,local_14,local_18);
    if ((iVar2 != 0) && ((int)((uint)*local_10 * 0x1000000) < 0)) {
      FUN_00015020(local_c,0,0);
    }
  }
  else {
    FUN_00018e44(s_command_stall__0001c3c2);
    FUN_00018e44(s_Setup___0x_x_0x_x_0x_x_0x_x_0x_x_0001c3e2,*local_10,local_10[1],
                 *(undefined2 *)(local_10 + 2),*(undefined2 *)(local_10 + 4),
                 *(undefined2 *)(local_10 + 6));
    FUN_00016c28(local_c,0);
  }
  return;
}


