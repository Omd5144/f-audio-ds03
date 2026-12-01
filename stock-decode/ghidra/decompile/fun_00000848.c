/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00000848  entry: 0x00000848
 * Size: 110 bytes   Signature: undefined FUN_00000848(void)
 */

void FUN_00000848(void)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  
  piVar1 = DAT_000008d0;
  if ((((*DAT_000008d0 != DAT_000008d4) || ((char)DAT_000008d0[0x12] == '\0')) ||
      (*(char *)((int)DAT_000008d0 + 0x46) != '\0')) || (*DAT_000008d8 - DAT_000008d0[4] < 0)) {
    return;
  }
  *(undefined1 *)((int)DAT_000008d0 + 0x3f) = 1;
  piVar2 = piVar1 + 1;
  if (*piVar2 == 0) {
    piVar2 = (int *)&DAT_20001d80;
  }
  iVar3 = *piVar2;
  FUN_00000644();
  FUN_0000d608(iVar3);
  FUN_000008dc();
  *(undefined1 *)(piVar1 + 0x12) = 0;
  *(byte *)((int)piVar1 + 0x5f) = *(byte *)((int)piVar1 + 0x5f) | 1;
  *(undefined1 *)((int)piVar1 + 0x49) = 0;
  *(undefined1 *)((int)piVar1 + 0x4a) = 0;
  *(undefined1 *)((int)piVar1 + 0x5d) = 0;
  if (*(char *)((int)piVar1 + 0x4b) != -1) {
    *(char *)((int)piVar1 + 0x4b) = *(char *)((int)piVar1 + 0x4b) + '\x01';
  }
  *(undefined1 *)((int)piVar1 + 0x3f) = 0;
  return;
}


