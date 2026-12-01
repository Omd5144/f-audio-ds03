/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000e960  entry: 0x0000e960
 * Size: 74 bytes   Signature: undefined FUN_0000e960(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_0000e960(undefined1 *param_1,undefined4 param_2,byte param_3)

{
  undefined2 uVar1;
  undefined4 uVar2;
  
  if ((_DAT_e000ed04 & 0x1ff) != 0) {
    return false;
  }
  if (param_1 == (undefined1 *)0x0) {
    uVar2 = 0xffffffff;
  }
  else {
    *param_1 = 4;
    param_1[0xc] = param_3 ^ 1;
    uVar2 = 0;
    *(undefined4 *)(param_1 + 4) = 0;
    *(undefined4 *)(param_1 + 8) = param_2;
    uVar1 = FUN_0000e368();
    *(undefined2 *)(param_1 + 2) = uVar1;
  }
  *(undefined4 *)(_DAT_2000006c + 0x1c) = uVar2;
  return param_1 != (undefined1 *)0x0;
}


