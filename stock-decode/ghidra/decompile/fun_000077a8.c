/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000077a8  entry: 0x000077a8
 * Size: 142 bytes   Signature: undefined FUN_000077a8(void)
 */

undefined4 FUN_000077a8(int param_1,uint param_2)

{
  undefined4 local_14;
  byte bStack_f;
  
  local_14 = 0;
  param_2 = param_2 & 0x3c00;
  if (param_2 != 0) {
    bStack_f = (byte)(param_2 >> 8);
    if ((int)((uint)bStack_f * 0x4000000) < 0) {
      local_14 = 0x38a;
    }
    else if ((int)((uint)bStack_f * 0x10000000) < 0) {
      local_14 = 0x389;
    }
    else if ((int)((uint)bStack_f * 0x20000000) < 0) {
      local_14 = 0x386;
    }
    else if ((int)((uint)bStack_f * 0x8000000) < 0) {
      local_14 = 0x387;
    }
    FUN_00007838(param_1,param_2);
    *(uint *)(param_1 + 0x10) = *(uint *)(param_1 + 0x10) | 0x300;
  }
  return local_14;
}


