/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_0000e4a8  entry: 0x0000e4a8
 * Size: 150 bytes   Signature: undefined FUN_0000e4a8(void)
 */

void FUN_0000e4a8(int param_1)

{
  char cVar1;
  
  if (*(char *)(param_1 + 0x16e) != '\0') {
    FUN_00015020(param_1,*(undefined1 *)(*(int *)(param_1 + 0xe0) + 0x18),param_1 + 0x174,1);
    if ((*(int *)(*(int *)(param_1 + 0xe4) + 0x3c) == 0) ||
       (cVar1 = (**(code **)(*(int *)(param_1 + 0xe4) + 0x3c))(), cVar1 == '\0')) {
      if (*(char *)(param_1 + 0x177) == '\0') {
        *(undefined1 *)(param_1 + 0x174) = 0;
      }
      else {
        *(char *)(param_1 + 0x177) = *(char *)(param_1 + 0x177) + -1;
        if (*(char *)(param_1 + 0x177) == '\0') {
          *(undefined1 *)(param_1 + 0x174) = 0;
        }
      }
    }
    else {
      *(char *)(param_1 + 0x174) = cVar1;
      *(undefined1 *)(param_1 + 0x177) = 5;
    }
  }
  return;
}


