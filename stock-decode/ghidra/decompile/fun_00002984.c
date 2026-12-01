/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00002984  entry: 0x00002984
 * Size: 48 bytes   Signature: undefined FUN_00002984(void)
 */

void FUN_00002984(undefined4 param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = (param_2 & 0x7fffffff) >> 0x14;
  uVar1 = param_2 & 0xfffff | 0x100000;
  if (uVar2 < 0x3ff) {
    return;
  }
  if (uVar2 < 0x434) {
    FUN_000026f8(param_1,uVar1,-(uVar2 - 0x433));
    return;
  }
  FUN_000026da(param_1,uVar1);
  return;
}


