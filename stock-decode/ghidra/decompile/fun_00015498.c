/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00015498  entry: 0x00015498
 * Size: 262 bytes   Signature: undefined FUN_00015498(void)
 */

undefined1 FUN_00015498(int param_1,byte param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  undefined1 local_9;
  
  iVar4 = *(int *)(param_1 + 4);
  uVar5 = 1 << (param_2 & 0xf | (param_2 & 0x80) >> 3);
  bVar2 = param_2 & 0xf;
  bVar1 = -((char)param_2 >> 7);
  bVar3 = bVar1 | bVar2 << 1;
  iVar6 = *(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40;
  *(uint *)(iVar6 + 0x38) = *(uint *)(iVar6 + 0x38) & 0xfffffffe;
  FUN_000145d8(param_1,param_2);
  if (((*(uint *)(iVar4 + 0x1b0) & uVar5) == 0) && ((*(uint *)(iVar4 + 0x1b8) & uVar5) == 0)) {
    *(undefined4 *)(*(int *)(param_1 + 0x18) + (uint)bVar3 * 0x40) = 0;
    if (bVar2 == 0) {
      uVar7 = 0xffffff73;
      if (bVar1 != 0) {
        uVar7 = 0xff73ffff;
      }
      *(uint *)(iVar4 + 0x1c0) = *(uint *)(iVar4 + 0x1c0) & uVar7;
    }
    else {
      uVar7 = 0xffffff73;
      if (bVar1 != 0) {
        uVar7 = 0xff73ffff;
      }
      iVar4 = iVar4 + (uint)bVar2 * 4;
      *(uint *)(iVar4 + 0x1c0) = *(uint *)(iVar4 + 0x1c0) & uVar7;
    }
    *(uint *)(param_1 + 0xa0) = *(uint *)(param_1 + 0xa0) & ~uVar5;
    local_9 = 1;
  }
  else {
    local_9 = 0;
  }
  return local_9;
}


