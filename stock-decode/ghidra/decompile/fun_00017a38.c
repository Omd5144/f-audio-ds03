/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017a38  entry: 0x00017a38
 * Size: 142 bytes   Signature: undefined FUN_00017a38(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00017a38(int param_1)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  uint local_14;
  
  if ((_DAT_e000ed04 & 0x1ff) == 0) {
    if (*(int *)(_DAT_2000006c + 0x28) == 0) {
      *(undefined4 *)(_DAT_2000006c + 0x1c) = 0xfffffff1;
      uVar4 = 0;
    }
    else {
      iVar2 = FUN_00018918(param_1,&local_14,1);
      if (iVar2 == 0) {
        bVar1 = (bool)isCurrentModePrivileged();
        if (bVar1) {
          enableIRQinterrupts((local_14 & 1) == 1);
        }
        uVar4 = 0;
      }
      else {
        iVar2 = *(int *)(_DAT_2000006c + 4);
        do {
          iVar3 = iVar2;
          if (iVar3 == 0 || iVar3 == param_1) break;
          iVar2 = *(int *)(iVar3 + 0x24);
        } while (iVar3 != *(int *)(iVar3 + 0x24));
        if (iVar3 == 0) {
          bVar1 = (bool)isCurrentModePrivileged();
          if (bVar1) {
            enableIRQinterrupts((local_14 & 1) == 1);
          }
          uVar4 = 0;
          *(undefined4 *)(_DAT_2000006c + 0x1c) = 0xffffffef;
        }
        else {
          uVar4 = 1;
          FUN_00017ea8(param_1,1);
          FUN_00018438();
          bVar1 = (bool)isCurrentModePrivileged();
          if (bVar1) {
            enableIRQinterrupts((local_14 & 1) == 1);
          }
          *(undefined4 *)(_DAT_2000006c + 0x1c) = 0;
        }
      }
    }
  }
  else {
    uVar4 = 0;
  }
  return uVar4;
}


