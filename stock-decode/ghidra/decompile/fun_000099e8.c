/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000099e8  entry: 0x000099e8
 * Size: 484 bytes   Signature: undefined FUN_000099e8(void)
 */

int FUN_000099e8(uint param_1,undefined4 *param_2)

{
  int local_c;
  byte bStack_3;
  
  local_c = 0;
  if ((param_1 & 1) != 0) {
    if (param_2 != (undefined4 *)0x0) {
      *param_2 = 32000;
    }
    local_c = 1;
  }
  if ((int)(param_1 * 0x40000000) < 0) {
    if (param_2 != (undefined4 *)0x0) {
      param_2[local_c] = 0xac44;
    }
    local_c = local_c + 1;
  }
  if ((int)(param_1 * 0x20000000) < 0) {
    if (param_2 != (undefined4 *)0x0) {
      param_2[local_c] = FUN_0000bb80;
    }
    local_c = local_c + 1;
  }
  if ((int)(param_1 * 0x8000000) < 0) {
    if (param_2 != (undefined4 *)0x0) {
      param_2[local_c] = 0x15888;
    }
    local_c = local_c + 1;
  }
  if ((int)(param_1 * 0x4000000) < 0) {
    if (param_2 != (undefined4 *)0x0) {
      param_2[local_c] = 96000;
    }
    local_c = local_c + 1;
  }
  if ((int)(param_1 * 0x2000000) < 0) {
    if (param_2 != (undefined4 *)0x0) {
      param_2[local_c] = 0x2b110;
    }
    local_c = local_c + 1;
  }
  if ((int)(param_1 * 0x1000000) < 0) {
    if (param_2 != (undefined4 *)0x0) {
      param_2[local_c] = 0x2ee00;
    }
    local_c = local_c + 1;
  }
  bStack_3 = (byte)(param_1 >> 8);
  if ((param_1 & 0x100) != 0) {
    if (param_2 != (undefined4 *)0x0) {
      param_2[local_c] = 0x56220;
    }
    local_c = local_c + 1;
  }
  if ((int)((uint)bStack_3 * 0x40000000) < 0) {
    if (param_2 != (undefined4 *)0x0) {
      param_2[local_c] = 0x5dc00;
    }
    local_c = local_c + 1;
  }
  if ((int)((uint)bStack_3 * 0x20000000) < 0) {
    if (param_2 != (undefined4 *)0x0) {
      param_2[local_c] = 0xac440;
    }
    local_c = local_c + 1;
  }
  if ((int)((uint)bStack_3 * 0x10000000) < 0) {
    if (param_2 != (undefined4 *)0x0) {
      param_2[local_c] = 0xbb800;
    }
    local_c = local_c + 1;
  }
  return local_c;
}


