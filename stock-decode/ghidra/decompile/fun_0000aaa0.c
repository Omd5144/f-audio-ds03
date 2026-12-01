/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000aaa0  entry: 0x0000aaa0
 * Size: 250 bytes   Signature: undefined FUN_0000aaa0(void)
 */

int FUN_0000aaa0(uint param_1)

{
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  
  if (param_1 < 0x2b1100) {
    if ((param_1 * -0x485cd7b9 >> 7 | param_1 * -0x72000000) < 0x15d87) {
      if (param_1 * 0x80 < 0x1770000) {
        local_14 = 0x1770000;
      }
      else {
        local_14 = param_1 << 7;
      }
      local_10 = local_14;
    }
    else {
      if (param_1 * 0x80 < 0x1588800) {
        local_18 = 0x1588800;
      }
      else {
        local_18 = param_1 << 7;
      }
      local_10 = local_18;
    }
  }
  else if (param_1 < 0x1588800) {
    if (param_1 * 4 < 0x1588800) {
      local_1c = 0x1588800;
    }
    else {
      local_1c = param_1 << 2;
    }
    local_10 = local_1c;
  }
  else if (0x15887ff < param_1) {
    local_10 = param_1 << 1;
  }
  FUN_00018e44(s_sample_rate__d__>_PLL__d_0001c1c9,param_1,local_10);
  return local_10;
}


