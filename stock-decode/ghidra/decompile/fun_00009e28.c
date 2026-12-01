/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00009e28  entry: 0x00009e28
 * Size: 42 bytes   Signature: undefined FUN_00009e28(void)
 */

void FUN_00009e28(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = FUN_00005588();
  *(undefined2 *)(param_1 + 2) = 0x5555;
  *(undefined2 *)(param_1 + 2) = 0xaaaa;
  FUN_000055a0(uVar1);
  return;
}


