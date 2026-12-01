/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00014de0  entry: 0x00014de0
 * Size: 236 bytes   Signature: undefined FUN_00014de0(void)
 */

void FUN_00014de0(int param_1)

{
  byte bVar1;
  int iVar2;
  byte *pbVar3;
  uint uVar4;
  byte local_1e;
  
  iVar2 = *(int *)(param_1 + 4);
  if ((*(uint *)(iVar2 + 0x1ac) & 1) != 0) {
    pbVar3 = (byte *)(*(int *)(param_1 + 0x18) + 0x30);
    bVar1 = *pbVar3 >> 7;
    FUN_000144e0(param_1,0,bVar1);
    FUN_000144e0(param_1,0,bVar1 ^ 1);
    FUN_000148e8(param_1,0);
    FUN_00009878(param_1,pbVar3);
  }
  uVar4 = *(uint *)(iVar2 + 0x1bc);
  *(uint *)(iVar2 + 0x1bc) = uVar4;
  if (uVar4 != 0) {
    for (local_1e = 0; local_1e < 8; local_1e = local_1e + 1) {
      if ((uVar4 >> local_1e & 1) != 0) {
        FUN_000149b8(param_1,local_1e,0);
      }
      if ((uVar4 >> (local_1e + 0x10 & 0xff) & 1) != 0) {
        FUN_000149b8(param_1,local_1e,1);
      }
    }
  }
  return;
}


