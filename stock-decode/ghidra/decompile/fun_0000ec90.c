/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000ec90  entry: 0x0000ec90
 * Size: 190 bytes   Signature: undefined FUN_0000ec90(void)
 */

void FUN_0000ec90(int param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 *local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined1 local_18;
  char *local_14;
  uint local_10;
  int local_c;
  
  if (param_1 == 1) {
    local_24 = 0x20002320;
    local_28 = (undefined4 *)&DAT_20000304;
  }
  else {
    if (param_1 == 2) {
      return;
    }
    if (param_1 != 3) {
      return;
    }
    local_24 = 0x20002b20;
    local_28 = (undefined4 *)&DAT_20000308;
  }
  local_20 = 0x800;
  local_18 = 3;
  local_1c = 0x6661;
  local_14 = s_I2C_Driver_0001c430;
  local_10 = param_2;
  local_c = param_1;
  uVar1 = FUN_0000cc78(&local_24,param_2 | param_1 << 0x1c,0);
  *local_28 = uVar1;
  FUN_00017358(*local_28,1000);
  return;
}


