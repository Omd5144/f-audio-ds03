/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000eeb0  entry: 0x0000eeb0
 * Size: 114 bytes   Signature: undefined FUN_0000eeb0(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0000eeb0(undefined1 *param_1,int param_2,int param_3)

{
  int iVar1;
  undefined2 uVar2;
  undefined4 uVar3;
  
  if ((_DAT_e000ed04 & 0x1ff) != 0) {
    return 0;
  }
  if (*(int *)(_DAT_2000006c + 0x28) == 0) {
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0;
    }
    if (param_1 == (undefined1 *)0x0 || param_2 == 0) {
      uVar3 = 0xffffffff;
    }
    else {
      if (0 < param_3) {
        *param_1 = 6;
        *(undefined4 *)(param_1 + 0x1c) = 0;
        *(undefined4 *)(param_1 + 4) = 0;
        *(int *)(param_1 + 8) = param_2;
        *(int *)(param_1 + 0xc) = param_3;
        *(int *)(param_1 + 0x10) = param_3;
        *(undefined4 *)(param_1 + 0x14) = 0;
        *(undefined4 *)(param_1 + 0x18) = 0;
        uVar2 = FUN_0000e368();
        iVar1 = _DAT_2000006c;
        *(undefined2 *)(param_1 + 2) = uVar2;
        *(int *)(param_1 + 0x1c) = iVar1;
        *(undefined4 *)(iVar1 + 0x1c) = 0;
        *(undefined1 **)(iVar1 + 0x28) = param_1;
        return 1;
      }
      uVar3 = 0xfffffff3;
    }
  }
  else {
    uVar3 = 0xfffffff2;
  }
  *(undefined4 *)(_DAT_2000006c + 0x1c) = uVar3;
  return 0;
}


