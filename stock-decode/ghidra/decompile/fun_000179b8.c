/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_000179b8  entry: 0x000179b8
 * Size: 128 bytes   Signature: undefined FUN_000179b8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_000179b8(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  uint local_18;
  
  iVar2 = FUN_00018918(param_1,&local_18,1);
  if (iVar2 == 0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((local_18 & 1) == 1);
    }
  }
  else if (((_DAT_e000ed04 & 0x1ff) == 0) && (_DAT_2000006c == param_1)) {
    *(undefined4 *)(_DAT_2000006c + 0x1c) = 0xfffffff0;
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((local_18 & 1) == 1);
    }
  }
  else {
    if (*(int *)(param_1 + 0x28) != 0) {
      bVar1 = (bool)isCurrentModePrivileged();
      if (bVar1) {
        enableIRQinterrupts((local_18 & 1) == 1);
      }
      uVar3 = FUN_00017810(*(undefined4 *)(param_1 + 0x28),param_2,param_3,param_4);
      return uVar3;
    }
    *(undefined4 *)(_DAT_2000006c + 0x1c) = 0xfffffff1;
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((local_18 & 1) == 1);
    }
  }
  return 0xffffffff;
}


