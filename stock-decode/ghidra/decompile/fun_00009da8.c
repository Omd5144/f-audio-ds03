/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00009da8  entry: 0x00009da8
 * Size: 84 bytes   Signature: undefined FUN_00009da8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00009da8(undefined1 *param_1,int param_2)

{
  int iVar1;
  undefined1 *puVar2;
  int local_8;
  undefined1 *local_4;
  
  local_8 = param_2;
  local_4 = param_1;
  while (iVar1 = local_8 + -1, local_8 != 0) {
    puVar2 = local_4 + 1;
    *local_4 = *(undefined1 *)((short)_DAT_200005f6 + 0x200003ae);
    _DAT_200005f6 = _DAT_200005f6 + 1;
    local_8 = iVar1;
    local_4 = puVar2;
    if (0x1ff < _DAT_200005f6) {
      _DAT_200005f6 = 0;
    }
  }
  return;
}


