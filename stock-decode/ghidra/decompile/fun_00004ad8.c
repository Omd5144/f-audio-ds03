/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00004ad8  entry: 0x00004ad8
 * Size: 198 bytes   Signature: undefined FUN_00004ad8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00004ad8(undefined1 param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 local_18;
  
  uVar1 = FUN_00004570(0x10000d);
  uVar3 = (undefined4)((ulonglong)uVar1 * 0x12);
  uVar2 = (undefined4)((ulonglong)uVar1 * 0x12 >> 0x20);
  switch(param_1) {
  case 0:
    local_18 = FUN_000025e0(uVar3,uVar2,_DAT_400d80f0 & 0x3f,0);
    break;
  case 1:
    local_18 = FUN_000025e0(uVar3,uVar2,(_DAT_400d80f0 & 0x3fff) >> 8,0);
    break;
  case 2:
    local_18 = FUN_000025e0(uVar3,uVar2,(_DAT_400d80f0 & 0x3fffff) >> 0x10,0);
    break;
  case 3:
    local_18 = FUN_000025e0(uVar3,uVar2,(_DAT_400d80f0 & 0x3fffffff) >> 0x18,0);
    break;
  default:
    local_18 = 0;
  }
  return local_18;
}


