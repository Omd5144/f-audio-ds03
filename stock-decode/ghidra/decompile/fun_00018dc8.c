/* Ghidra decompile — DS03 stock V9.76E, base 0x0
 * Function: FUN_00018dc8  entry: 0x00018dc8
 * Size: 122 bytes   Signature: undefined FUN_00018dc8(void)
 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_00018dc8(char *param_1,uint *param_2)

{
  bool bVar1;
  uint uVar2;
  undefined4 uVar3;
  
  uVar2 = 0;
  bVar1 = (bool)isCurrentModePrivileged();
  if (bVar1) {
    uVar2 = isIRQinterruptsEnabled();
  }
  disableIRQinterrupts();
  if (param_1 == (char *)0x0) {
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((uVar2 & 1) == 1);
    }
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0;
    }
    uVar3 = 0xffffffff;
  }
  else {
    if (*param_1 == '\x01') {
      if (param_2 != (uint *)0x0) {
        *param_2 = (uint)(byte)param_1[0x14];
      }
      bVar1 = (bool)isCurrentModePrivileged();
      if (bVar1) {
        enableIRQinterrupts((uVar2 & 1) == 1);
      }
      if ((_DAT_e000ed04 & 0x1ff) == 0) {
        *(undefined4 *)(_DAT_2000006c + 0x1c) = 0;
        return 1;
      }
      return 1;
    }
    bVar1 = (bool)isCurrentModePrivileged();
    if (bVar1) {
      enableIRQinterrupts((uVar2 & 1) == 1);
    }
    if ((_DAT_e000ed04 & 0x1ff) != 0) {
      return 0;
    }
    uVar3 = 0xfffffffe;
  }
  *(undefined4 *)(_DAT_2000006c + 0x1c) = uVar3;
  return 0;
}


