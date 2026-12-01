/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000ca60  entry: 0x0000ca60
 * Size: 88 bytes   Signature: undefined FUN_0000ca60(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0000ca60(undefined4 param_1)

{
  undefined4 uVar1;
  undefined2 *puVar2;
  
  uVar1 = FUN_0000cb98(param_1,_DAT_401f4410);
  uVar1 = FUN_0000cb98(uVar1,_DAT_401f4420);
  uVar1 = FUN_0000cb98(uVar1,_DAT_401f4430);
  puVar2 = (undefined2 *)FUN_0000cb98(uVar1,_DAT_401f4440);
  *puVar2 = 0;
  return;
}


