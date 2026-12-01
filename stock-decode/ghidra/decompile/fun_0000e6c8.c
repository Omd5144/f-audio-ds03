/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000e6c8  entry: 0x0000e6c8
 * Size: 266 bytes   Signature: undefined FUN_0000e6c8(void)
 */

int FUN_0000e6c8(undefined4 param_1,undefined1 *param_2)

{
  int iVar1;
  
  param_2[2] = 0;
  FUN_00007848(param_1,0x7f00);
  if ((param_2[1] & 1) == 0) {
    if ((int)((uint)(byte)param_2[1] * 0x40000000) < 0) {
      iVar1 = FUN_00007e78(param_1,*param_2,1);
      if (iVar1 != 0) {
        FUN_0000e6a0(param_1);
        return -200;
      }
      FUN_00007890(param_1,0x401);
    }
  }
  else {
    iVar1 = FUN_00007e78(param_1,*param_2,0);
    if (iVar1 != 0) {
      FUN_0000e6a0(param_1);
      return -200;
    }
    FUN_00007890(param_1,0x401);
  }
  iVar1 = FUN_00017530(param_2 + 0x10,500);
  if (iVar1 == 0) {
    if ((int)((uint)(byte)param_2[2] * 0x40000000) < 0) {
      return -0xca;
    }
    if ((int)((uint)(byte)param_2[2] * 0x20000000) < 0) {
      return -0xca - (uint)(byte)param_2[3];
    }
    if ((param_2[2] & 1) != 0) {
      return 0;
    }
  }
  else if (iVar1 == 0x2000) {
    FUN_0000e6a0(param_1);
    return -0xc9;
  }
  FUN_0000e6a0(param_1);
  return -1;
}


