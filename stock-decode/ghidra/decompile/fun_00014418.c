/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00014418  entry: 0x00014418
 * Size: 198 bytes   Signature: undefined FUN_00014418(void)
 */

void FUN_00014418(int param_1,byte param_2)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar2 = *(int *)(param_1 + 4);
  bVar1 = param_2 & 0xf;
  if (bVar1 == 0) {
    uVar4 = 0xfffffffe;
    if ((char)param_2 < '\0') {
      uVar4 = 0xfffeffff;
    }
    *(uint *)(iVar2 + 0x1c0) = *(uint *)(iVar2 + 0x1c0) & uVar4;
  }
  else {
    uVar4 = 0xfffffffe;
    if ((char)param_2 < '\0') {
      uVar4 = 0xfffeffff;
    }
    iVar3 = iVar2 + (uint)bVar1 * 4;
    *(uint *)(iVar3 + 0x1c0) = *(uint *)(iVar3 + 0x1c0) & uVar4;
    uVar4 = 0x40;
    if ((char)param_2 < '\0') {
      uVar4 = 0x400000;
    }
    iVar2 = iVar2 + (uint)bVar1 * 4;
    *(uint *)(iVar2 + 0x1c0) = *(uint *)(iVar2 + 0x1c0) | uVar4;
  }
  FUN_000145d8(param_1,param_2);
  *(uint *)(param_1 + 0xa4) =
       *(uint *)(param_1 + 0xa4) & ~(1 << (param_2 & 0xf | (param_2 & 0x80) >> 3));
  return;
}


