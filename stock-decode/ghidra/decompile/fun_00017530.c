/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00017530  entry: 0x00017530
 * Size: 252 bytes   Signature: undefined FUN_00017530(void)
 */

/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_00017530(char *param_1,int param_2)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  
  if ((_DAT_e000ed04 & 0x1ff) != 0) {
    return -1;
  }
  if (param_1 == (char *)0x0) {
    *(undefined4 *)(_DAT_2000006c + 0x1c) = 0xffffffff;
    return -1;
  }
  uVar5 = 0;
  bVar2 = (bool)isCurrentModePrivileged();
  if (bVar2) {
    uVar5 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  if (*param_1 != '\x03') {
    bVar2 = (bool)isCurrentModePrivileged();
    if (bVar2) {
      enableIRQinterrupts((uVar5 & 1) == 1);
    }
    *(undefined4 *)(_DAT_2000006c + 0x1c) = 0xfffffffe;
    return -1;
  }
  if (param_1[9] != '\0') {
    if (param_1[8] != '\0') {
      param_1[9] = '\0';
    }
    bVar2 = (bool)isCurrentModePrivileged();
    if (bVar2) {
      enableIRQinterrupts((uVar5 & 1) == 1);
    }
    *(undefined4 *)(_DAT_2000006c + 0x1c) = 0;
    return 0;
  }
  if (param_2 == 0) {
    bVar2 = (bool)isCurrentModePrivileged();
    if (bVar2) {
      enableIRQinterrupts((uVar5 & 1) == 1);
    }
    *(undefined4 *)(_DAT_2000006c + 0x1c) = 0;
    return 0x2000;
  }
  FUN_00018030(param_1,param_2,4);
  FUN_00018438();
  iVar3 = _DAT_2000006c;
  bVar2 = (bool)isCurrentModePrivileged();
  if (bVar2) {
    enableIRQinterrupts((uVar5 & 1) == 1);
  }
  bVar1 = *(byte *)(_DAT_2000006c + 0x14);
  while ((bVar1 != 0 && ((bVar1 & 8) == 0))) {
    bVar1 = *(byte *)(_DAT_2000006c + 0x14);
  }
  if ((bVar1 & 8) == 8) {
    *(undefined4 *)(_DAT_2000006c + 0x1c) = 0x4000;
    return 0x4000;
  }
  iVar4 = *(int *)(_DAT_2000006c + 0x1c);
  *(undefined4 *)(_DAT_2000006c + 0x1c) = 0;
  if (iVar4 != 0) {
    return iVar4;
  }
  if (param_2 < 1) {
    return 0;
  }
  return (uint)(*(int *)(iVar3 + 0x18) == 0) << 0xd;
}


