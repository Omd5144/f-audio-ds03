/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00014d50  entry: 0x00014d50
 * Size: 138 bytes   Signature: undefined FUN_00014d50(void)
 */

void FUN_00014d50(undefined4 *param_1)

{
  int iVar1;
  
  iVar1 = param_1[1];
  *(undefined4 *)(iVar1 + 0x1ac) = *(undefined4 *)(iVar1 + 0x1ac);
  *(undefined4 *)(iVar1 + 0x1bc) = *(undefined4 *)(iVar1 + 0x1bc);
  do {
    *(undefined4 *)(iVar1 + 0x1b4) = 0xff00ff;
  } while ((*(uint *)(iVar1 + 0x1b0) & 0xff00ff) != 0);
  if (*(int *)(iVar1 + 0x184) * 0x800000 < 0) {
    *(undefined1 *)(param_1 + 0x36) = 1;
  }
  else {
    *(undefined1 *)(param_1 + 0x36) = 1;
    FUN_00014898(param_1);
    if (param_1[0x2d] != 0) {
      (*(code *)param_1[0x2d])(*param_1);
    }
    *(undefined1 *)(param_1 + 0x36) = 0;
  }
  return;
}


