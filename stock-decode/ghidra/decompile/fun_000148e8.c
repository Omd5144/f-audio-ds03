/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000148e8  entry: 0x000148e8
 * Size: 140 bytes   Signature: undefined FUN_000148e8(void)
 */

void FUN_000148e8(int param_1,sbyte param_2)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = *(int *)(param_1 + 4);
  bVar1 = true;
  *(int *)(iVar2 + 0x1ac) = 1 << param_2;
  while (bVar1) {
    *(uint *)(iVar2 + 0x140) = *(uint *)(iVar2 + 0x140) | 0x2000;
    iVar3 = *(int *)(param_1 + 0x18) + (uint)(byte)(param_2 << 1) * 0x40;
    *(undefined4 *)(iVar3 + 0x30) = *(undefined4 *)(iVar3 + 0x28);
    iVar3 = *(int *)(param_1 + 0x18) + (uint)(byte)(param_2 << 1) * 0x40;
    *(undefined4 *)(iVar3 + 0x34) = *(undefined4 *)(iVar3 + 0x2c);
    if (*(int *)(iVar2 + 0x140) * 0x40000 < 0) {
      bVar1 = false;
    }
  }
  *(uint *)(iVar2 + 0x140) = *(uint *)(iVar2 + 0x140) & 0xffffdfff;
  return;
}


