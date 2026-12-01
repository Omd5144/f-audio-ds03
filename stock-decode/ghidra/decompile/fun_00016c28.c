/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00016c28  entry: 0x00016c28
 * Size: 248 bytes   Signature: undefined FUN_00016c28(void)
 */

void FUN_00016c28(int param_1,byte param_2)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = *(int *)(param_1 + 4);
  bVar2 = param_2 & 0xf;
  bVar1 = -((char)param_2 >> 7);
  FUN_000145d8(param_1,param_2);
  if ((*(uint *)(*(int *)(param_1 + 0x18) + (uint)(byte)(bVar1 | bVar2 << 1) * 0x40) >> 0xf & 1) ==
      0) {
    if (bVar2 == 0) {
      uVar4 = 1;
      if (bVar1 != 0) {
        uVar4 = 0x10000;
      }
      *(uint *)(iVar3 + 0x1c0) = *(uint *)(iVar3 + 0x1c0) | uVar4;
    }
    else {
      uVar4 = 1;
      if (bVar1 != 0) {
        uVar4 = 0x10000;
      }
      iVar3 = iVar3 + (uint)bVar2 * 4;
      *(uint *)(iVar3 + 0x1c0) = *(uint *)(iVar3 + 0x1c0) | uVar4;
    }
  }
  else if (bVar2 == 0) {
    *(uint *)(iVar3 + 0x1c0) = *(uint *)(iVar3 + 0x1c0) | 0x10001;
  }
  else {
    iVar3 = iVar3 + (uint)bVar2 * 4;
    *(uint *)(iVar3 + 0x1c0) = *(uint *)(iVar3 + 0x1c0) | 0x10001;
  }
  *(uint *)(param_1 + 0xa4) =
       *(uint *)(param_1 + 0xa4) | 1 << (param_2 & 0xf | (param_2 & 0x80) >> 3);
  return;
}


