/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00014cf0  entry: 0x00014cf0
 * Size: 96 bytes   Signature: undefined FUN_00014cf0(void)
 */

void FUN_00014cf0(undefined4 *param_1)

{
  if ((-1 < *(int *)(param_1[1] + 0x184) * 0x800000) &&
     (*(byte *)((int)param_1 + 0xd6) =
           ((byte)((uint)*(undefined4 *)(param_1[1] + 0x184) >> 0x18) & 0xf) >> 2,
     *(char *)(param_1 + 0x36) != '\0')) {
    FUN_00014898(param_1);
    *(undefined1 *)(param_1 + 0x36) = 0;
    if (param_1[0x2d] != 0) {
      (*(code *)param_1[0x2d])(*param_1);
    }
  }
  return;
}


