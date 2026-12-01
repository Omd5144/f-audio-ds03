/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00019f72  entry: 0x00019f72
 * Size: 34 bytes   Signature: undefined FUN_00019f72(void)
 */

void FUN_00019f72(undefined4 *param_1)

{
  undefined4 *puVar1;
  
  (*DAT_00019f94)();
  puVar1 = DAT_00019f98;
  *DAT_00019f98 = *param_1;
  *(undefined2 *)(puVar1 + 1) = *(undefined2 *)(param_1 + 2);
  *(undefined1 *)((int)puVar1 + 6) = *(undefined1 *)((int)param_1 + 0xe);
  *(undefined1 *)((int)puVar1 + 7) = *(undefined1 *)((int)param_1 + 10);
  puVar1[2] = DAT_00019f9c;
  return;
}


