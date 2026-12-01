/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00001964  entry: 0x00001964
 * Size: 216 bytes   Signature: undefined FUN_00001964(void)
 */

undefined4 FUN_00001964(int param_1,int param_2)

{
  char cVar1;
  ushort uVar2;
  ushort uVar3;
  undefined4 uVar4;
  
  if (*(char *)(param_1 + 4) == '\0') {
    uVar4 = 0;
    uVar2 = *(short *)(param_1 + 0xc) + 1;
    *(ushort *)(param_1 + 0xc) = uVar2;
    if (0x5db < uVar2) {
      *(undefined2 *)(param_1 + 0xc) = 0;
      uVar4 = 1;
      *(byte *)(param_1 + 9) = *(byte *)(param_1 + 9) ^ 1;
    }
  }
  else {
    uVar4 = 0;
  }
  cVar1 = *(char *)(param_1 + 1);
  if (cVar1 == '\0') {
    if (*(char *)(param_2 + 0xd) == '\0') {
      if (((*(char *)(param_1 + 4) == '\0') && (*(char *)(param_1 + 0x17) == '\0')) &&
         (uVar2 = *(short *)(param_1 + 0xe) + 1, *(ushort *)(param_1 + 0xe) = uVar2, 0x2ed < uVar2))
      {
        uVar4 = 1;
        *(undefined1 *)(param_1 + 0x17) = 1;
        FUN_000018ac(0);
      }
      goto LAB_000019ee;
    }
  }
  else {
    if (0x2ed < *(ushort *)(param_1 + 10)) {
      *(undefined2 *)(param_1 + 10) = 0;
      *(undefined1 *)(param_1 + 8) = 0;
      *(undefined1 *)(param_1 + 3) = 0;
      *(undefined1 *)(param_1 + 1) = 0;
      return 1;
    }
    *(ushort *)(param_1 + 10) = *(ushort *)(param_1 + 10) + 1;
  }
  *(undefined2 *)(param_1 + 0xe) = 0;
  if (*(char *)(param_1 + 0x17) != '\0') {
    *(undefined1 *)(param_1 + 0x17) = 0;
    FUN_000018ac(*(undefined1 *)(param_2 + 0x18));
    cVar1 = *(char *)(param_1 + 1);
    uVar4 = 1;
  }
  if (cVar1 != '\0') {
    return uVar4;
  }
LAB_000019ee:
  if ((*(char *)(param_1 + 6) != '\0') &&
     (cVar1 = *(char *)(param_1 + 6) + -1, *(char *)(param_1 + 6) = cVar1, cVar1 == '\0')) {
    *(undefined1 *)(param_1 + 5) = 0;
  }
  if (*(char *)(param_1 + 4) == '\0') {
    cVar1 = *(char *)(param_2 + 0x1a);
    if (cVar1 == '\0') {
      uVar2 = 0x5dc;
    }
    else {
      if (cVar1 == '\x03') {
        return uVar4;
      }
      uVar2 = 0x1d4c;
      if (cVar1 == '\x01') {
        uVar2 = 0x1194;
      }
    }
    uVar3 = *(ushort *)(param_1 + 10);
    if (uVar3 < uVar2) {
      uVar3 = uVar3 + 1;
      *(ushort *)(param_1 + 10) = uVar3;
    }
    if (uVar2 <= uVar3) {
      uVar4 = 2;
      *(undefined1 *)(param_1 + 6) = 0;
      *(undefined2 *)(param_1 + 4) = 1;
    }
  }
  return uVar4;
}


