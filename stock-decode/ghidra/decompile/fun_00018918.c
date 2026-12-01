/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00018918  entry: 0x00018918
 * Size: 132 bytes   Signature: undefined FUN_00018918(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00018918(char *param_1,uint *param_2,int param_3)

{
  bool bVar1;
  undefined4 uVar2;
  uint uVar3;
  
  uVar3 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar3 = isIRQinterruptsEnabled();
  }
  *param_2 = uVar3;
  disableIRQinterrupts();
  if (param_1 == (char *)0x0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((*param_2 & 1) == 1);
    }
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0;
    }
    uVar2 = 0xffffffff;
  }
  else if (*param_1 == '\x01') {
    if ((param_3 == 0) || (-1 < param_1[0x14])) {
      return 1;
    }
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((*param_2 & 1) == 1);
    }
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0;
    }
    uVar2 = 0xfffffffb;
  }
  else {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((*param_2 & 1) == 1);
    }
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0;
    }
    uVar2 = 0xfffffffe;
  }
  *(undefined4 *)(_DAT_2000006c + 0x1c) = uVar2;
  return 0;
}


