/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00010960  entry: 0x00010960
 * Size: 322 bytes   Signature: undefined FUN_00010960(void)
 */

void FUN_00010960(undefined4 param_1)

{
  char *pcVar1;
  int local_34;
  undefined1 local_2c [21];
  undefined1 local_17;
  undefined4 local_c;
  
  local_2c[0] = 0;
  local_c = param_1;
  switch(param_1) {
  case 0:
    FUN_0000269c(local_2c,(&PTR_s_15_sec_0001b7c0)[DAT_20000318]);
    break;
  case 1:
    FUN_00018e64(local_2c,s_Vol__d_0001c281 + 4,DAT_2000031c);
    break;
  case 2:
    pcVar1 = s_rotation_0001c361;
    if (DAT_20000320 != '\0') {
      pcVar1 = s_normal_0001c324;
    }
    FUN_0000269c(local_2c,pcVar1);
    break;
  case 3:
    pcVar1 = s_disable_0001c2a8;
    if (DAT_200002f6 != '\0') {
      pcVar1 = s_enable_0001c2a1;
    }
    FUN_0000269c(local_2c,pcVar1);
    break;
  case 4:
    FUN_0000269c(local_2c,(&PTR_s_l_phase_fast_roll_off_0001b774)[DAT_200002e0]);
    break;
  case 5:
    FUN_0000269c(local_2c,(&PTR_DAT_0001b640)[DAT_200002d5]);
    break;
  case 6:
    pcVar1 = s_disable_0001c2a8;
    if (DAT_200002d8 != '\0') {
      pcVar1 = s_enable_0001c2a1;
    }
    FUN_0000269c(local_2c,pcVar1);
  }
  for (local_34 = FUN_0000268e(local_2c); local_34 < 0x15; local_34 = local_34 + 1) {
    local_2c[local_34] = 0x20;
  }
  local_17 = 0;
  FUN_00010580(0,2,local_2c);
  return;
}


